#include "spinner.h"

#include <QDebug>
#include <QEasingCurve>
#include <QGraphicsOpacityEffect>
#include <QPaintEvent>
#include <QPainter>
#include <QPropertyAnimation>

SpinnerWidget::SpinnerWidget(QWidget *parent)
    : QWidget(parent)
{
    setFixedSize(96, 96);

    m_opacityEffect = new QGraphicsOpacityEffect(this);
    m_opacityEffect->setOpacity(0.0);
    setGraphicsEffect(m_opacityEffect);

    m_spinAnimation = new QPropertyAnimation(this, "angle", this);
    m_spinAnimation->setStartValue(0);
    m_spinAnimation->setEndValue(360);
    m_spinAnimation->setDuration(1200);
    m_spinAnimation->setLoopCount(-1);
    m_spinAnimation->setEasingCurve(QEasingCurve::Linear);
    qDebug() << "[CREATE] SpinnerWidget (properties angle/spinColor registered)";
}

int SpinnerWidget::angle() const
{
    return m_angle;
}

void SpinnerWidget::setAngle(int angle)
{
    m_angle = angle;
    update();
}

QColor SpinnerWidget::spinColor() const
{
    return m_spinColor;
}

void SpinnerWidget::setSpinColor(const QColor &color)
{
    m_spinColor = color;
    update();
}

void SpinnerWidget::startSpin()
{
    m_spinAnimation->start();
    qDebug() << "[SPIN] start (angle 0->360, Linear, loop=-1)";
}

void SpinnerWidget::stopSpin()
{
    m_spinAnimation->stop();
    qDebug() << "[SPIN] stop";
}

bool SpinnerWidget::spinning() const
{
    return m_spinAnimation->state() == QAbstractAnimation::Running;
}

void SpinnerWidget::fadeIn(int duration)
{
    auto *animation = new QPropertyAnimation(m_opacityEffect, "opacity", this);
    animation->setDuration(duration);
    animation->setStartValue(m_opacityEffect->opacity());
    animation->setEndValue(1.0);
    animation->setEasingCurve(QEasingCurve::OutQuad);
    animation->start(QAbstractAnimation::DeleteWhenStopped);
}

void SpinnerWidget::fadeOut(int duration)
{
    auto *animation = new QPropertyAnimation(m_opacityEffect, "opacity", this);
    animation->setDuration(duration);
    animation->setStartValue(m_opacityEffect->opacity());
    animation->setEndValue(0.0);
    animation->setEasingCurve(QEasingCurve::OutQuad);
    animation->start(QAbstractAnimation::DeleteWhenStopped);
}

void SpinnerWidget::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);

    painter.save();
    painter.translate(rect().center());
    painter.rotate(m_angle);

    const int radius = 34;
    const int dotSize = 8;
    for (int i = 0; i < 12; ++i) {
        painter.save();
        painter.rotate(i * 30);
        QColor color = m_spinColor;
        color.setAlpha(40 + (215 * i) / 11);
        painter.setPen(Qt::NoPen);
        painter.setBrush(color);
        painter.drawEllipse(QRect(-dotSize / 2, -radius - dotSize / 2,
                                  dotSize, dotSize));
        painter.restore();
    }
    painter.restore();
}
