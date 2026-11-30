#pragma once

#include <QObject>

#include <spdr/aperture.hxx>
#include <spdr/aperturestate.hxx>
#include <spdr/features/switchfeature.hxx>

#include "renderinghelpers.hxx"
#include "tilefeaturegraphicsobject.hxx"

class TileGraphicsObject;

namespace Rendering
{
    // Graphics object that represents a switch feature on a SpDr tile.
    class SwitchFeatureObject : public TileFeatureGraphicsObject
    {
        Q_OBJECT

    public: // == Metrics and color constants
        constexpr static qreal pivotToBorderPadding = 45.0f;
        constexpr static qreal pivotDiameter = 17.0f;
        constexpr static QColor pivotOutlineColor{0x4b, 0x4b, 0x4b};
        constexpr static qreal stemIndicatorWidth = 20.0f;
        constexpr static qreal stemIndicatorToBorderPadding = 16.0f;
        constexpr static qreal straightIndicatorWidth = 37.0f;
        constexpr static qreal straightIndicatorToBorderPadding = 49.0f;
        constexpr static qreal branchIndicatorToPivotPadding = 10.0f;
        constexpr static qreal branchIndicatorLength = 21.0f;
        constexpr static qreal branchAngle = 27.0;

    public:
        SwitchFeatureObject(const Openstw::SpDr::SwitchFeature* feature, TileGraphicsObject* parent);

    public:
        virtual QRectF boundingRect() const override;
        virtual void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override;

    protected:
        virtual void positionSelf() override;

    protected:
        // Paint the entire switch. This should be called with any required
        // rotation state already applied, and with the adjusted feature orientation
        // passed. This method will always draw a switch with the branch pointing up!
        void paintSwitch(QPainter* painter, const QRectF& boundingRect, Openstw::SpDr::FeatureOrientation orientation);

        // Draw the horizontal track going from left to right, which includes the
        // switch stem and straight arm.
        void paintHorizontalTrackBase(QPainter* painter, const QRectF& boundingRect);

        // Calculate the dimensions and location of the Weichentaste.
        QRectF measureWeichenTaste(const QRectF& boundingRect, Openstw::SpDr::FeatureOrientation orientation);

        // Draw the occupancy indicator for the switch stem.
        void paintStemIndicator(QPainter* painter, const QRectF& boundingRect,
                                Openstw::SpDr::FeatureOrientation orientation);

        // Draw the occupancy indicator for the switch straight arm.
        void paintStraightIndicator(QPainter* painter, const QRectF& boundingRect,
                                    Openstw::SpDr::FeatureOrientation orientation);

        // Draw the switch diverging arm.
        void paintBranch(QPainter* painter, const QRectF& boundingRect, Openstw::SpDr::FeatureOrientation orientation);

    protected:
        // The feature we are rendering.
        const Openstw::SpDr::SwitchFeature* m_feature;

        // Aperture representing the switch stem.
        const Openstw::SpDr::Aperture* m_stemLamp;

        // Aperture representing the straight switch branch
        const Openstw::SpDr::Aperture* m_straightLamp;

        // Aperture representing the diverging switch branch
        const Openstw::SpDr::Aperture* m_branchLamp;

        // Button representing the Weichentaste.
        Openstw::SpDr::Button* m_weichenTaste;
    };
}
