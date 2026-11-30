

#include "weichentaste.hxx"

#include <QPainter>

namespace Rendering
{
    WeichenTaste::WeichenTaste(Openstw::SpDr::Button* button, TileFeatureGraphicsObject* parent)
        : ButtonObject{button, u"Weichentaste", parent}
    {
    }

    void WeichenTaste::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget)
    {
        painter->save();

        // Let the base class do clipping and other common painter setup.
        ButtonObject::paint(painter, option, widget);

        const auto boundingRect = this->boundingRect();

        painter->setPen(QPen{outlineColor, 1.0f});
        painter->setBrush(Qt::black);
        painter->drawEllipse(boundingRect);

        painter->restore();
    }
}