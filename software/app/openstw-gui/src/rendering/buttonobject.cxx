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
            qCDebug(catGui()) << "Left click on button " << this->name() << Qt::endl;

            this->button()->setState(Openstw::SpDr::ButtonState::Pressed);
        }
    }

    void ButtonObject::mouseReleaseEvent(QGraphicsSceneMouseEvent* event)
    {
        if (event->button() & Qt::MouseButton::LeftButton)
        {
            qCDebug(catGui()) << "Left click release on button " << this->name() << Qt::endl;

            this->button()->setState(Openstw::SpDr::ButtonState::Released);
        }
    }

    void ButtonObject::contextMenuEvent(QGraphicsSceneContextMenuEvent* event)
    {
        QMenu contextMenu{event->widget()};
        contextMenu.addSection(this->name().toString());
        contextMenu.addAction("Help");

        contextMenu.exec(event->screenPos());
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