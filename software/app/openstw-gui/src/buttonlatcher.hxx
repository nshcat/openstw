#pragma once

#include <QObject>
#include <QSet>
#include <QTimer>
#include <chrono>

#include <spdr/button.hxx>

#include "logging.hxx"

using namespace std::chrono_literals;

// Class that takes care of button latching, which makes interacting
// with the SpDr tiles possible with a mouse.
// Each Stelltisch requires exactly one button latcher instance.
class ButtonLatcher : public QObject
{
    Q_OBJECT

public:
    // Timeout after which the currently latched-in button chord gets
    // automatically unlatched if no further new inputs arrive in time.
    constexpr static auto AutoReleaseTimeout = 3s;

public:
    // Construct new button latcher instance.
    explicit ButtonLatcher(QObject* parent = nullptr);

public slots:
    // Notify the button latcher that a button is currently being held.
    // This causes the chord timer to be stopped, and no latched buttons
    // will be released as long as the button is held.
    // After the button is no longer held, `onButtonLatched` should be emitted,
    // which will cause the auto release timer to restart again.
    void onButtonHeld(const Openstw::SpDr::Button* button);

    // Notify the button latcher that a button was clicked and latched.
    // This will restart the latched button auto release timer.
    void onButtonLatched(const Openstw::SpDr::Button* button);

signals:
    // Emitted when the button latcher has determined that all latched buttons
    // should be released.
    void buttonsReleased();

protected slots:
    // Emitted whenever our auto release timer elapses.
    void onTimerElapsed();

protected:
    // Whether theres currently an active latched button chord.
    bool chordActive() const;

protected:
    // Timer we use for latch release timeout. Each new latched button
    // will reset this timer, affording the user more time to complete
    // their intended button chord.
    QTimer* m_releaseTimer;

    // Collection of buttons that are currently latched in.
    QSet<const Openstw::SpDr::Button*> m_latchedButtons{};
};
