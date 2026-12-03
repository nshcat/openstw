#pragma once

#include <QObject>
#include <QSet>

#include <interlocking/request.hxx>

#include "button.hxx"
#include "tile.hxx"

namespace Openstw::SpDr
{
    // Class implementing a state machine that processes SpDr
    // button state changes, and if valid, translates them into
    // interlocking actions that can be passed to the interlocking system.
    // The button state changed signal of the stelltisch needs to connected
    // with this classes slot for processing button states externally.
    class InputProcessor : public QObject
    {
        Q_OBJECT

    public:
        // Construct new input processor instance.
        explicit InputProcessor(QObject* parent = nullptr);

    signals:
        // Emitted whenever a new request is issued as an reaction to
        // a button input sequence.
        void requestIssued(Openstw::Interlocking::Request* request);

    public slots:
        // Process a button state change signal.
        void onButtonStateChanged(const Openstw::SpDr::Tile* tile, const Openstw::SpDr::Button* button,
                                  Openstw::SpDr::ButtonState newState);

    protected:
        // The number of currently active buttons.
        qsizetype activeButtonCount() const;

    protected:
        // All buttons that are currently pressed down.
        QSet<const Button*> m_activeButtons{};

        // XXX State machine..
    };
}
