#include <tilegraphicsobject.hxx>

#include "switchfeatureobject.hxx"
#include "trackindicatorfeatureobject.hxx"

namespace Rendering
{
    SwitchFeatureObject::SwitchFeatureObject(const Openstw::SpDr::SwitchFeature* feature, TileGraphicsObject* parent)
        : TileFeatureGraphicsObject{feature, parent, true}, m_feature{feature}
    {
        // Retrieve the switch occupancy indicator lamps.
        this->m_stemLamp = this->linkAperture(feature->stemLamp());
        this->m_straightLamp = this->linkAperture(feature->straightLamp());
        this->m_branchLamp = this->linkAperture(feature->branchLamp());

        // Retrieve the Weichentaste button, and construct graphics object
        // representing it.
        auto* weichenTasteButton = this->linkButton(feature->weichenTaste());
        this->m_weichenTaste = new WeichenTaste{weichenTasteButton, this};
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

    void SwitchFeatureObject::afterSetup()
    {
        // Setup dimensions of our Weichentaste graphics object.
        this->m_weichenTaste->setup(this->measureWeichenTaste(this->boundingRect(), this->m_feature->orientation()));
    }

    void SwitchFeatureObject::paintSwitch(QPainter* painter, const QRectF& boundingRect,
                                          Openstw::SpDr::FeatureOrientation orientation)
    {
        painter->save();

        // First, draw the black, horizontal track graphic that includes
        // both the switch stem and straight arm.
        this->paintHorizontalTrackBase(painter, boundingRect);

        // Then, draw the stem and straight arm occupancy indicators.
        this->paintStemIndicator(painter, boundingRect, orientation);
        this->paintStraightIndicator(painter, boundingRect, orientation);

        // Afterwards, draw the branching arm, including its black track graphic
        // and its occupancy indicator.
        this->paintBranch(painter, boundingRect, orientation);

        painter->restore();
    }

    void SwitchFeatureObject::paintHorizontalTrackBase(QPainter* painter, const QRectF& boundingRect)
    {
        painter->save();

        const QRectF trackRect{
            boundingRect.left(),
            centerWithin(TrackIndicatorFeatureObject::trackThickness, boundingRect.height(), boundingRect.top()),
            boundingRect.width(), TrackIndicatorFeatureObject::trackThickness};

        painter->setPen(rectanglePen(Qt::black, 1.0f));
        painter->setBrush(Qt::black);
        painter->drawRect(adjustRectForBorder(trackRect, 1.0f));

        painter->restore();
    }

    QRectF SwitchFeatureObject::measureWeichenTaste(const QRectF& boundingRect,
                                                    Openstw::SpDr::FeatureOrientation orientation)
    {
        const qreal pivotXPos = (orientation == Openstw::SpDr::FeatureOrientation::Forward)
                                    ? boundingRect.left() + pivotToBorderPadding
                                    : boundingRect.right() - pivotToBorderPadding - pivotDiameter;

        return QRectF{pivotXPos, centerWithin(pivotDiameter, boundingRect.height(), boundingRect.top()), pivotDiameter,
                      pivotDiameter};
    }

    void SwitchFeatureObject::paintStemIndicator(QPainter* painter, const QRectF& boundingRect,
                                                 Openstw::SpDr::FeatureOrientation orientation)
    {
        painter->save();

        const auto indicatorColor = this->apertureRenderColor(this->m_stemLamp);

        const qreal indicatorXPos = (orientation == Openstw::SpDr::FeatureOrientation::Forward)
                                        ? boundingRect.left() + stemIndicatorToBorderPadding
                                        : boundingRect.right() - stemIndicatorToBorderPadding - stemIndicatorWidth;

        const QRectF indicatorRect{
            indicatorXPos,
            centerWithin(TrackIndicatorFeatureObject::trackIndicatorHeight, boundingRect.height(), boundingRect.top()),
            stemIndicatorWidth, TrackIndicatorFeatureObject::trackIndicatorHeight};

        painter->setPen(rectanglePen(indicatorColor, 1.0f));
        painter->setBrush(indicatorColor);
        painter->drawRect(adjustRectForBorder(indicatorRect, 1.0f));

        painter->restore();
    }

    void SwitchFeatureObject::paintStraightIndicator(QPainter* painter, const QRectF& boundingRect,
                                                     Openstw::SpDr::FeatureOrientation orientation)
    {
        painter->save();

        const auto indicatorColor = this->apertureRenderColor(this->m_straightLamp);

        const qreal indicatorXPos =
            (orientation == Openstw::SpDr::FeatureOrientation::Forward)
                ? boundingRect.right() - straightIndicatorToBorderPadding - straightIndicatorWidth
                : boundingRect.left() + straightIndicatorToBorderPadding;

        const QRectF indicatorRect{
            indicatorXPos,
            centerWithin(TrackIndicatorFeatureObject::trackIndicatorHeight, boundingRect.height(), boundingRect.top()),
            straightIndicatorWidth, TrackIndicatorFeatureObject::trackIndicatorHeight};

        painter->setPen(rectanglePen(indicatorColor, 1.0f));
        painter->setBrush(indicatorColor);
        painter->drawRect(adjustRectForBorder(indicatorRect, 1.0f));

        painter->restore();
    }

    void SwitchFeatureObject::paintBranch(QPainter* painter, const QRectF& boundingRect,
                                          Openstw::SpDr::FeatureOrientation orientation)
    {
        painter->save();

        const auto switchButtonRect = this->measureWeichenTaste(boundingRect, orientation);

        const qreal trackCrossSection = TrackIndicatorFeatureObject::trackThickness * 1.135;

        const auto upperHalfRect = this->tileGraphicsObject()->horizontalDrawingAreaRect(VerticalDirection::Top);

        const auto branchIndicatorColor = this->apertureRenderColor(this->m_branchLamp);

        const qreal extraLength = 25.0f;

        const QRectF trackRect{centerWithin(TrackIndicatorFeatureObject::trackThickness, switchButtonRect.width(),
                                            switchButtonRect.left()),
                               boundingRect.top() - extraLength / 2.0f, TrackIndicatorFeatureObject::trackThickness,
                               (switchButtonRect.top() - boundingRect.top()) + extraLength};

        const QRectF indicatorRect{centerWithin(TrackIndicatorFeatureObject::trackIndicatorHeight,
                                                switchButtonRect.width(), switchButtonRect.left()),
                                   switchButtonRect.top() - branchIndicatorToPivotPadding - branchIndicatorLength,
                                   TrackIndicatorFeatureObject::trackIndicatorHeight, branchIndicatorLength};

        {
            painter->save();

            painter->translate(switchButtonRect.center());
            painter->rotate(orientation == Openstw::SpDr::FeatureOrientation::Forward ? branchAngle : -branchAngle);
            painter->translate(-switchButtonRect.center());

            painter->setPen(rectanglePen(Qt::black, 1.0f));
            painter->setBrush(Qt::black);
            painter->drawRect(adjustRectForBorder(trackRect, 1.0f));

            painter->setPen(rectanglePen(branchIndicatorColor, 1.0f));
            painter->setBrush(branchIndicatorColor);
            painter->drawRect(adjustRectForBorder(indicatorRect, 1.0f));

            painter->restore();
        }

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
        this->paintSwitch(painter, boundingRect, adjustedOrientation);

        painter->restore();
    }
}