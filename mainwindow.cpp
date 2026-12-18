#include "mainwindow.h"

#include "overlays.h"
#include "spinner.h"

#include <QColor>
#include <QComboBox>
#include <QDebug>
#include <QEasingCurve>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QParallelAnimationGroup>
#include <QPauseAnimation>
#include <QPlainTextEdit>
#include <QPropertyAnimation>
#include <QPushButton>
#include <QResizeEvent>
#include <QSequentialAnimationGroup>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent)
    : QWidget(parent)
{
    setupUi();
    log(QStringLiteral("Готово. Анимации тикают в цикле событий — GUI остаётся отзывчивым."));
}

MainWindow::~MainWindow()
{
    qDebug() << "[DESTROY] MainWindow";
}

void MainWindow::setupUi()
{
    setWindowTitle(QStringLiteral("Анимации свойств: QPropertyAnimation / группы / спиннер"));
    resize(720, 620);

    m_rootLayout = new QVBoxLayout(this);
    m_rootLayout->setContentsMargins(12, 12, 12, 12);
    m_rootLayout->setSpacing(8);

    m_stage = new QFrame(this);
    m_stage->setFixedHeight(280);
    m_stage->setStyleSheet(QStringLiteral(
        "QFrame { background:#f5f6fa; border:1px solid #dcdde1; border-radius:6px; }"));
    m_rootLayout->addWidget(m_stage);

    m_demoBox = new QWidget(m_stage);
    m_demoBox->setStyleSheet(QStringLiteral("background:#e67e22; border-radius:8px;"));
    m_demoBox->setGeometry(20, 20, 90, 90);

    m_spinner = new SpinnerWidget(m_stage);
    m_spinner->setGeometry(m_stage->width() / 2 - 48,
                           m_stage->height() / 2 - 48, 96, 96);

    m_note = new NotificationWidget(this);
    m_note->hide();

    m_controlRow1 = new QHBoxLayout();
    m_spinButton = new QPushButton(QStringLiteral("Спиннер: старт/стоп"), this);
    m_colorButton = new QPushButton(QStringLiteral("Цвет спиннера (анимация)"), this);
    m_geometryButton = new QPushButton(QStringLiteral("Геометрия бокса"), this);
    m_easingCombo = new QComboBox(this);
    m_easingCombo->addItems({QStringLiteral("Linear"),
                             QStringLiteral("InOutQuad"),
                             QStringLiteral("OutBounce"),
                             QStringLiteral("OutElastic")});
    m_easingCombo->setCurrentIndex(1);
    m_controlRow1->addWidget(m_spinButton);
    m_controlRow1->addWidget(m_colorButton);
    m_controlRow1->addWidget(m_geometryButton);
    m_controlRow1->addWidget(m_easingCombo);
    m_controlRow1->addStretch();
    m_rootLayout->addLayout(m_controlRow1);

    m_controlRow2 = new QHBoxLayout();
    m_groupButton = new QPushButton(QStringLiteral("Группа (par+seq+pause)"), this);
    m_dialogButton = new QPushButton(QStringLiteral("Диалог (fade)"), this);
    m_noteButton = new QPushButton(QStringLiteral("Уведомление (slide)"), this);
    m_controlRow2->addWidget(m_groupButton);
    m_controlRow2->addWidget(m_dialogButton);
    m_controlRow2->addWidget(m_noteButton);
    m_controlRow2->addStretch();
    m_rootLayout->addLayout(m_controlRow2);

    m_probeEdit = new QLineEdit(this);
    m_probeEdit->setPlaceholderText(
        QStringLiteral("Печатайте здесь во время анимаций — интерфейс не замерзает"));
    m_rootLayout->addWidget(m_probeEdit);

    m_log = new QPlainTextEdit(this);
    m_log->setReadOnly(true);
    m_rootLayout->addWidget(m_log, 1);

    m_status = new QLabel(this);
    m_status->setWordWrap(true);
    m_rootLayout->addWidget(m_status);

    connect(m_spinButton, &QPushButton::clicked, this, &MainWindow::toggleSpinner);
    connect(m_colorButton, &QPushButton::clicked, this, &MainWindow::animateSpinColor);
    connect(m_geometryButton, &QPushButton::clicked, this, &MainWindow::animateGeometry);
    connect(m_groupButton, &QPushButton::clicked, this, &MainWindow::runGroupDemo);
    connect(m_dialogButton, &QPushButton::clicked, this, &MainWindow::showDialog);
    connect(m_noteButton, &QPushButton::clicked, this, &MainWindow::showNotification);
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    if (m_spinner && m_stage) {
        m_spinner->move(m_stage->width() / 2 - 48,
                        m_stage->height() / 2 - 48);
    }
}

void MainWindow::log(const QString &line)
{
    if (m_log)
        m_log->appendPlainText(line);
    qDebug().noquote() << line;
    if (m_status)
        m_status->setText(line);
}

QEasingCurve MainWindow::selectedEasing() const
{
    switch (m_easingCombo->currentIndex()) {
    case 0: return QEasingCurve(QEasingCurve::Linear);
    case 1: return QEasingCurve(QEasingCurve::InOutQuad);
    case 2: return QEasingCurve(QEasingCurve::OutBounce);
    default: return QEasingCurve(QEasingCurve::OutElastic);
    }
}

void MainWindow::toggleSpinner()
{
    if (m_spinner->spinning()) {
        m_spinner->stopSpin();
        m_spinner->fadeOut();
        log(QStringLiteral("[SPIN] останов + fade out"));
    } else {
        m_spinner->startSpin();
        m_spinner->fadeIn();
        log(QStringLiteral("[SPIN] старт + fade in"));
    }
}

void MainWindow::animateSpinColor()
{
    m_colorAlternate = !m_colorAlternate;
    auto *animation = new QPropertyAnimation(m_spinner, "spinColor", this);
    animation->setDuration(800);
    animation->setStartValue(m_spinner->spinColor());
    animation->setEndValue(m_colorAlternate
                               ? QColor(QStringLiteral("#e74c3c"))
                               : QColor(QStringLiteral("#3498db")));
    animation->setEasingCurve(QEasingCurve::InOutQuad);
    animation->start(QAbstractAnimation::DeleteWhenStopped);
    log(QStringLiteral("[COLOR] анимация spinColor -> %1")
            .arg(m_colorAlternate ? QStringLiteral("#e74c3c")
                                  : QStringLiteral("#3498db")));
}

void MainWindow::animateGeometry()
{
    m_geometryAlternate = !m_geometryAlternate;
    const QRect from = m_demoBox->geometry();
    const QRect to = m_geometryAlternate
        ? QRect(m_stage->width() - 160, m_stage->height() - 160, 140, 140)
        : QRect(20, 20, 90, 90);

    auto *animation = new QPropertyAnimation(m_demoBox, "geometry", this);
    animation->setDuration(900);
    animation->setStartValue(from);
    animation->setEndValue(to);
    animation->setEasingCurve(selectedEasing());
    animation->start(QAbstractAnimation::DeleteWhenStopped);
    log(QStringLiteral("[GEOM] geometry -> (%1,%2,%3x%4), easing=%5")
            .arg(to.x()).arg(to.y()).arg(to.width()).arg(to.height())
            .arg(m_easingCombo->currentText()));
}

void MainWindow::runGroupDemo()
{
    auto *sequence = new QSequentialAnimationGroup(this);

    auto *parallel1 = new QParallelAnimationGroup(sequence);
    auto *position1 = new QPropertyAnimation(m_demoBox, "pos");
    position1->setDuration(700);
    position1->setStartValue(m_demoBox->pos());
    position1->setEndValue(
        QPoint(m_stage->width() - 110, m_stage->height() - 110));
    position1->setEasingCurve(QEasingCurve::InOutQuad);

    auto *size1 = new QPropertyAnimation(m_demoBox, "size");
    size1->setDuration(700);
    size1->setStartValue(m_demoBox->size());
    size1->setEndValue(QSize(90, 90));
    size1->setEasingCurve(QEasingCurve::InOutQuad);
    parallel1->addAnimation(position1);
    parallel1->addAnimation(size1);

    auto *pause = new QPauseAnimation(500);

    auto *parallel2 = new QParallelAnimationGroup(sequence);
    auto *position2 = new QPropertyAnimation(m_demoBox, "pos");
    position2->setDuration(700);
    position2->setStartValue(
        QPoint(m_stage->width() - 110, m_stage->height() - 110));
    position2->setEndValue(QPoint(20, 20));
    position2->setEasingCurve(QEasingCurve::OutCubic);

    auto *size2 = new QPropertyAnimation(m_demoBox, "size");
    size2->setDuration(700);
    size2->setStartValue(QSize(90, 90));
    size2->setEndValue(QSize(140, 140));
    size2->setEasingCurve(QEasingCurve::OutCubic);
    parallel2->addAnimation(position2);
    parallel2->addAnimation(size2);

    sequence->addAnimation(parallel1);
    sequence->addAnimation(pause);
    sequence->addAnimation(parallel2);

    connect(sequence, &QSequentialAnimationGroup::finished, this, [this] {
        log(QStringLiteral("[GROUP] последовательность завершена"));
    });
    sequence->start(QAbstractAnimation::DeleteWhenStopped);
    log(QStringLiteral("[GROUP] sequential(parallel(pos+size), pause 500, parallel(обратно))"));
}

void MainWindow::showDialog()
{
    if (!m_dialog)
        m_dialog = new FadeDialog(this);
    m_dialog->showAnimated();
    log(QStringLiteral("[DIALOG] показан с fade in"));
}

void MainWindow::showNotification()
{
    m_note->showAnimated(
        QStringLiteral("Операция завершена! Это уведомление: slide -> pause -> fade."));
    log(QStringLiteral("[NOTIFY] уведомление запущено"));
}
