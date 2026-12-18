#include "overlays.h"

#include <QDebug>
#include <QEasingCurve>
#include <QGraphicsOpacityEffect>
#include <QLabel>
#include <QPaintEvent>
#include <QPainter>
#include <QPauseAnimation>
#include <QPropertyAnimation>
#include <QPushButton>
#include <QSequentialAnimationGroup>
#include <QVBoxLayout>

NotificationWidget::NotificationWidget(QWidget *parent)
    : QWidget(parent)
{
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(12, 10, 12, 10);

    m_label = new QLabel(this);
    m_label->setWordWrap(true);
    m_label->setFixedWidth(236);
    m_label->setStyleSheet(QStringLiteral("color: white;"));
    layout->addWidget(m_label);

    m_opacityEffect = new QGraphicsOpacityEffect(this);
    m_opacityEffect->setOpacity(0.0);
    setGraphicsEffect(m_opacityEffect);

    m_group = new QSequentialAnimationGroup(this);
    connect(m_group, &QSequentialAnimationGroup::finished, this, [this] {
        hide();
        qDebug() << "[NOTIFY] группа завершена, уведомление скрыто";
    });
    qDebug() << "[CREATE] NotificationWidget";
}

void NotificationWidget::showAnimated(const QString &text, int slideMs,
                                      int holdMs, int fadeMs)
{
    if (!parentWidget())
        return;

    m_label->setText(text);
    const int height = m_label->sizeHint().height() + 20;
    setFixedSize(260, height);

    const QRect target(parentWidget()->width() - width() - 12, 12, width(), height);
    const QRect offscreen(parentWidget()->width(), 12, width(), height);

    setGeometry(offscreen);
    m_opacityEffect->setOpacity(1.0);
    raise();
    show();

    m_group->clear();

    auto *slide = new QPropertyAnimation(this, "geometry");
    slide->setDuration(slideMs);
    slide->setStartValue(offscreen);
    slide->setEndValue(target);
    slide->setEasingCurve(QEasingCurve::OutCubic);

    auto *pause = new QPauseAnimation(holdMs);

    auto *fade = new QPropertyAnimation(m_opacityEffect, "opacity");
    fade->setDuration(fadeMs);
    fade->setStartValue(1.0);
    fade->setEndValue(0.0);
    fade->setEasingCurve(QEasingCurve::InQuad);

    m_group->addAnimation(slide);
    m_group->addAnimation(pause);
    m_group->addAnimation(fade);
    m_group->start();

    qDebug() << "[NOTIFY] показ: slide" << slideMs << "мс, hold" << holdMs
             << "мс, fade" << fadeMs << "мс";
}

void NotificationWidget::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(44, 62, 80, 235));
    painter.drawRoundedRect(rect(), 10, 10);
}

FadeDialog::FadeDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(QStringLiteral("Диалог с плавным появлением"));
    setModal(false);

    auto *layout = new QVBoxLayout(this);
    auto *label = new QLabel(
        QStringLiteral("Я появился через анимацию windowOpacity.\n"
                       "Закройте меня — будет плавное исчезновение."),
        this);
    auto *closeButton = new QPushButton(QStringLiteral("Закрыть (fade out)"), this);
    layout->addWidget(label);
    layout->addWidget(closeButton);

    connect(closeButton, &QPushButton::clicked,
            this, &FadeDialog::fadeOutAndClose);
    qDebug() << "[CREATE] FadeDialog";
}

void FadeDialog::showAnimated()
{
    setWindowOpacity(0.0);
    show();

    auto *animation = new QPropertyAnimation(this, "windowOpacity", this);
    animation->setDuration(400);
    animation->setStartValue(0.0);
    animation->setEndValue(1.0);
    animation->setEasingCurve(QEasingCurve::InOutQuad);
    animation->start(QAbstractAnimation::DeleteWhenStopped);
    qDebug() << "[DIALOG] fade in (windowOpacity 0->1)";
}

void FadeDialog::fadeOutAndClose()
{
    auto *animation = new QPropertyAnimation(this, "windowOpacity", this);
    animation->setDuration(300);
    animation->setStartValue(windowOpacity());
    animation->setEndValue(0.0);
    animation->setEasingCurve(QEasingCurve::OutQuad);
    connect(animation, &QPropertyAnimation::finished, this, [this] {
        hide();
        setWindowOpacity(1.0);
    });
    animation->start(QAbstractAnimation::DeleteWhenStopped);
    qDebug() << "[DIALOG] fade out (windowOpacity -> 0)";
}
