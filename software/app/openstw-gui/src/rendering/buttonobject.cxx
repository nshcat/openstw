#include <QGraphicsSceneContextMenuEvent>
#include <QGraphicsSceneMouseEvent>
#include <QMenu>
#include <QPainter>

#include "buttonobject.hxx"
#include "logging.hxx"
#include "tilegraphicsobject.hxx"

namespace Rendering
{
    ButtonObject::ButtonObject(Openstw::SpDr::Button* button, QStringView name, TileFeatureGraphicsObject* parent)
        : QGraphicsObject{parent}, m_button{button}, m_name{name}, m_featureObject{parent}
    {
        // Retrieve the button latcher from the tile object.
        this->m_latcher = parent->tileGraphicsObject()->buttonLatcher();

        // Listen to the latch release signal emitted by the button latcher
        // clang-format off
        connect(this->m_latcher, &ButtonLatcher::buttonsReleased,
                this, &ButtonObject::onButtonsReleased);
        // clang-format on

        // We also need to redraw ourselved whenever the state of the underlying
        // SpDr button changes.
        // clang-format off
        connect(this->button(), &Openstw::SpDr::Button::stateChanged,
                this, &ButtonObject::onButtonStateChanged);
        // clang-format on
    }

    QStringView ButtonObject::name() const
    {
        return this->m_name;
    }

    Openstw::SpDr::Button* ButtonObject::button() const
    {
        return this->m_button;
    }

    void ButtonObject::mousePressEvent(QGraphicsSceneMouseEvent* event)
    {
        if (event->button() & Qt::MouseButton::LeftButton)
        {
            // Latch the button in.
            if (!this->button()->pressed())
            {
                qCDebug(catGui) << "Latched button " << this->button()->identifier() << Qt::endl;

                // Update the buttons state. This will send out button state changed
                // signals for other code to listen to.
                this->button()->setState(Openstw::SpDr::ButtonState::Pressed);

                // Notify the latcher that the button is currently being held.
                // This will start the latching sequence, and for as long as the
                // user holds the button, no auto release timer will run.
                this->m_latcher->onButtonHeld(this->button());
            }
        }
    }

    void ButtonObject::mouseReleaseEvent(QGraphicsSceneMouseEvent* event)
    {
        if (event->button() & Qt::MouseButton::LeftButton)
        {
            // If we are currently being held, tell the button latcher that
            // the user has finished holding the button.
            // This will start an auto release timer, which gets reset on each additional
            // button input added to the current chord.
            if (this->button()->pressed())
            {
                qCDebug(catGui) << "Button " << this->button()->identifier()
                                << " is no longer being held, notifying button latcher" << Qt::endl;

                this->m_latcher->onButtonLatched(this->button());
            }
        }
    }

    void ButtonObject::contextMenuEvent(QGraphicsSceneContextMenuEvent* event)
    {
        QMenu contextMenu{event->widget()};
        contextMenu.addSection(this->name().toString());
        contextMenu.addAction("Help");

        contextMenu.exec(event->screenPos());
    }

    void ButtonObject::onButtonsReleased()
    {
        // If this button is currently latched in, release it.
        if (this->button()->pressed())
        {
            qCDebug(catGui) << "Button " << this->name() << " has received release signal, unlatching" << Qt::endl;

            this->button()->setState(Openstw::SpDr::ButtonState::Released);
        }
    }

    void ButtonObject::onButtonStateChanged(Openstw::SpDr::ButtonState newState)
    {
        // Invalidate ourselves, causing a redraw to be queued.
        this->update();
    }

    void ButtonObject::setup(const QRectF& boundingRect)
    {
        const auto mouseButtons = Qt::MouseButton::LeftButton | Qt::MouseButton::RightButton;
        this->setAcceptedMouseButtons(mouseButtons);
        this->setCursor(Qt::PointingHandCursor);

        // Store given bounding rect, and position ourselves accordingly.
        this->m_boundingRect = boundingRect;

        // We set the position to be the top left corner of the tile, because this allows
        // the feature layer to specify the bounding rect of this button in coordinates
        // within its coordinate system.
        this->setPos(this->m_featureObject->tileGraphicsObject()->innerBoundingRect().topLeft());
    }

    QRectF ButtonObject::boundingRect() const
    {
        return this->m_boundingRect;
    }

    void ButtonObject::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget)
    {
        // Always clip to the bounding rectangle to make painting diagonal items
        // easier (by being able to use rotated rectangles)
        // painter->setClipRect(this->boundingRect());

        // Enable antialiasing
        painter->setRenderHint(QPainter::Antialiasing);
    }

    bool ButtonObject::providesContextMenu() const
    {
        // Buttons always provide context menus.
        return true;
    }
}