#pragma once

#include "buttonobject.hxx"

namespace Rendering
{
    // Graphics object representing a Weichentaste
    class WeichenTaste : public ButtonObject
    {
        Q_OBJECT

    public:
        constexpr static QColor outlineColor{0x4b, 0x4b, 0x4b};

    public:
        // Create new Weichentaste backed by given SpDr button, within given feature object.
        explicit WeichenTaste(Openstw::SpDr::Button* button, TileFeatureGraphicsObject* parent);

    public:
        // Paint the Weichentaste.
        virtual void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override;
    };
}
