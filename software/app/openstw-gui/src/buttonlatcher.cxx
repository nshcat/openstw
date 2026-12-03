#include "buttonlatcher.hxx"
#include "logging.hxx"

ButtonLatcher::ButtonLatcher(QObject* parent)
    : QObject{parent}
{
    // Create the auto release timer
    this->m_releaseTimer = new QTimer{this};
    this->m_releaseTimer->setInterval(AutoReleaseTimeout);
    this->m_releaseTimer->setSingleShot(true);
    this->m_releaseTimer->setTimerType(Qt::PreciseTimer);

    // And listen to its elapsed signal.
    // clang-format off
    connect(this->m_releaseTimer, &QTimer::timeout,
            this, &ButtonLatcher::onTimerElapsed);
    // clang-format on
}

void ButtonLatcher::onButtonHeld(const Openstw::SpDr::Button* button)
{
    // The user has clicked on a button. Figure out it is already part
    // of the current chord.
    if (this->m_latchedButtons.contains(button))
    {
        qCDebug(catGui) << "Ignoring button " << button->identifier() << ", already part of active chord" << Qt::endl;

        // We do not reset the auto release timer for buttons that are
        // clicked multiple times.
        return;
    }

    // Figure out if there is currently a chord active.
    if (!this->chordActive())
    {
        qCDebug(catGui) << "New button latch " << button->identifier() << ", starting new button chord" << Qt::endl;
    }
    else
    {
        // There was a chord active, make sure to immediately stop the auto release timer,
        // and keep it stopped for as long as the user holds the button!
        qCDebug(catGui) << "Button latch " << button->identifier()
                        << " added to active chord, suspending auto release timer" << Qt::endl;

        this->m_releaseTimer->stop();
    }

    // Either way, add the button to our current chord.
    this->m_latchedButtons.insert(button);
}

void ButtonLatcher::onButtonLatched(const Openstw::SpDr::Button* button)
{
    // Button must be part of the active chord - otherwise theres a bug somewhere!
    if (!this->m_latchedButtons.contains(button))
    {
        qCWarning(catGui) << "Got latched signal for button " << button->identifier()
                          << ", but button is not part of active chord!" << Qt::endl;
        return;
    }

    qCDebug(catGui) << "Button " << button->identifier() << " not held anymore, starting auto release timer"
                    << Qt::endl;

    // Restart the auto release timer
    this->m_releaseTimer->start();
}

void ButtonLatcher::onTimerElapsed()
{
    // We need to release all buttons.
    qCDebug(catGui) << "Button latch release timer elapsed, releasing all latched buttons" << Qt::endl;

    this->m_latchedButtons.clear();

    emit this->buttonsReleased();
}

bool ButtonLatcher::chordActive() const
{
    return !this->m_latchedButtons.isEmpty();
}