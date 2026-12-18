#ifndef SPINNER_H
#define SPINNER_H

#include <QColor>
#include <QWidget>

class QGraphicsOpacityEffect;
class QPropertyAnimation;

class SpinnerWidget : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(int angle READ angle WRITE setAngle)
    Q_PROPERTY(QColor spinColor READ spinColor WRITE setSpinColor)

public:
    explicit SpinnerWidget(QWidget *parent = nullptr);

    int angle() const;
    void setAngle(int angle);

    QColor spinColor() const;
    void setSpinColor(const QColor &color);

    void startSpin();
    void stopSpin();
    bool spinning() const;

    void fadeIn(int duration = 300);
    void fadeOut(int duration = 300);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    int m_angle = 0;
    QColor m_spinColor = QColor(QStringLiteral("#3498db"));
    QPropertyAnimation *m_spinAnimation = nullptr;
    QGraphicsOpacityEffect *m_opacityEffect = nullptr;
};

#endif
