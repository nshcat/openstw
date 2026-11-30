#include <tilegraphicsobject.hxx>

#include "switchfeatureobject.hxx"

namespace Rendering
{
    SwitchFeatureObject::SwitchFeatureObject(const Openstw::SpDr::SwitchFeature* feature, TileGraphicsObject* parent)
        : TileFeatureGraphicsObject{feature, parent, true}, m_feature{feature}
    {
        // Retrieve the switch occupancy indicator lamps.
        this->m_stemLamp = this->linkAperture(feature->stemLamp());
        this->m_straightLamp = this->linkAperture(feature->straightLamp());
        this->m_branchLamp = this->linkAperture(feature->branchLamp());

        // Retrieve the Weichentaste button.
        this->m_weichenTaste = this->linkButton(feature->weichenTaste());
    }

    QRectF SwitchFeatureObject::boundingRect() const
    {
        // We span the whole inner tile.
        return this->tileGraphicsObject()->innerBoundingRect();
    }

    void SwitchFeatureObject::positionSelf()
    {
        // Anchored to the top left of our bounding rect.
        this->setPos(this->boundingRect().topLeft());
    }

    void SwitchFeatureObject::paintSwitch(QPainter* painter, Openstw::SpDr::FeatureOrientation orientation)
    {
        painter->save();

        painter->restore();
    }

    void SwitchFeatureObject::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget)
    {
        painter->save();

        // Base class method call sets up clipping region.
        TileFeatureGraphicsObject::paint(painter, option, widget);

        // Retrieve our bounding rect, to avoid repeated calculations.
        const auto boundingRect = this->boundingRect();

        // We draw everything as if the branch direction is always up,
        // and rotate the drawing by 180 dregrees if the branch direction is actually
        // down.
        // This means that we also need to potentially adjust the orientation of the switch,
        // to cancel out the rotation we did.
        bool rotated{false};
        Openstw::SpDr::FeatureOrientation adjustedOrientation{this->m_feature->orientation()};

        if (this->m_feature->branchOrientation() == Openstw::SpDr::SwitchBranchOrientation::Down)
        {
            rotated = true;

            // Apply rotation matrix to the painter.
            painter->translate(boundingRect.center());
            painter->rotate(180.0);
            painter->translate(-boundingRect.center());

            // Reverse the feature orientation as well, in order to cancel out the rotation
            // we just applied.
            adjustedOrientation = Openstw::SpDr::invertOrientation(this->m_feature->orientation());
        }

        // Now, draw the actual switch.
        this->paintSwitch(painter, adjustedOrientation);

        painter->restore();
    }
}