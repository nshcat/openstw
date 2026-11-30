#include <QCursor>
#include <QPainter>

#include <core/enums.hxx>
#include <core/exception.hxx>

#include "../tilegraphicsobject.hxx"
#include "renderinghelpers.hxx"
#include "tilefeaturegraphicsobject.hxx"

namespace Rendering
{
    TileFeatureGraphicsObject::TileFeatureGraphicsObject(const Openstw::SpDr::FeatureLayer* featureLayer,
                                                         TileGraphicsObject* parent, bool requiresBlinkImpulse,
                                                         bool providesContextMenu)
        : QGraphicsObject(parent),
          IContextMenuProvider(),
          m_tileGraphicsObj{parent},
          m_providesContextMenu{providesContextMenu},
          m_featureLayer{featureLayer},
          m_requiresBlinkImpulse{requiresBlinkImpulse}
    {
        // If the sub class indicated that it contains apertures that might blink,
        // we need to invalidate and redraw the feature graphics object whenever
        // the global blink timer fires.
        if (this->m_requiresBlinkImpulse)
        {
            // clang-format off
            connect(this->blinkGenerator(), &BlinkGenerator::blink,
                    this, &TileFeatureGraphicsObject::onBlinkImpulse);
            // clang-format on
        }
    }

    const Openstw::SpDr::FeatureLayer* TileFeatureGraphicsObject::featureLayer() const
    {
        return this->m_featureLayer;
    }

    const Openstw::SpDr::Aperture* TileFeatureGraphicsObject::linkAperture(QStringView identifier)
    {
        // First, try to retrieve the requested aperture from the feature layer reference.
        const auto aperture = this->featureLayer()->aperture(identifier);

        // Since we do not want to require feature object subclasses to write lots
        // of boiler plater for error checking, we just throw here. Especially
        // because a missing aperture cant possibly be recovered from in a sane way.
        if (!aperture.has_value())
        {
            throw Openstw::Core::RuntimeError(
                "Feature layer of type '{}' does not contain aperture with identifier '{}'",
                Openstw::Core::toString(this->featureType()), identifier);
        }

        return this->linkAperture(aperture.value());
    }

    const Openstw::SpDr::Aperture* TileFeatureGraphicsObject::linkAperture(const Openstw::SpDr::Aperture* aperture)
    {
        // Listen to aperture state change events
        // clang-format off
        connect(aperture, &Openstw::SpDr::Aperture::stateChanged,
                this, &TileFeatureGraphicsObject::onApertureStateChanged);
        // clang-format on

        return aperture;
    }

    Openstw::SpDr::Button* TileFeatureGraphicsObject::linkButton(Openstw::SpDr::Button* button)
    {
        // Listen to button state change events
        // clang-format off
        connect(button, &Openstw::SpDr::Button::stateChanged,
                this, &TileFeatureGraphicsObject::onButtonStateChanged);
        // clang-format on

        return button;
    }

    Openstw::SpDr::Button* TileFeatureGraphicsObject::linkButton(QStringView identifier)
    {
        // First, try to retrieve the requested button from the feature layer reference.
        const auto button = this->featureLayer()->button(identifier);

        // Since we do not want to require feature object subclasses to write lots
        // of boiler plater for error checking, we just throw here. Especially
        // because a missing button cant possibly be recovered from in a sane way.
        if (!button.has_value())
        {
            throw Openstw::Core::RuntimeError("Feature layer of type '{}' does not contain button with identifier '{}'",
                                              Openstw::Core::toString(this->featureType()), identifier);
        }

        return this->linkButton(button.value());
    }

    Openstw::SpDr::FeatureTypeNS::FeatureType TileFeatureGraphicsObject::featureType() const
    {
        return this->featureLayer()->type();
    }

    void TileFeatureGraphicsObject::setup()
    {
        const auto mouseButtons = this->acceptsMouseInput();
        this->setAcceptedMouseButtons(mouseButtons.value_or(Qt::MouseButton::NoButton));
        if (mouseButtons.has_value())
            this->setCursor(Qt::PointingHandCursor);

        this->positionSelf();
        this->afterSetup();
    }

    TileGraphicsObject* TileFeatureGraphicsObject::tileGraphicsObject() const
    {
        return this->m_tileGraphicsObj;
    }

    bool TileFeatureGraphicsObject::providesContextMenu() const
    {
        return this->m_providesContextMenu;
    }

    std::optional<Qt::MouseButtons> TileFeatureGraphicsObject::acceptsMouseInput() const
    {
        return std::nullopt;
    }

    void TileFeatureGraphicsObject::afterSetup()
    {
        return;
    }

    void TileFeatureGraphicsObject::onBlinkImpulse(BlinkState state)
    {
        // Trigger a redraw of the feature graphics object.
        this->update();
    }

    void TileFeatureGraphicsObject::onApertureStateChanged(Openstw::SpDr::ApertureState state)
    {
        // Trigger a redraw of the feature graphics object.
        this->update();
    }

    void TileFeatureGraphicsObject::onButtonStateChanged(Openstw::SpDr::ButtonState state)
    {
        // Trigger a redraw of the feature graphics object.
        this->update();
    }

    void TileFeatureGraphicsObject::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget)
    {
        // Always clip to the bounding rectangle to make painting diagonal items
        // easier (by being able to use rotated rectangles)
        painter->setClipRect(this->boundingRect());

        // Enable antialiasing
        painter->setRenderHint(QPainter::Antialiasing);
    }

    BlinkGenerator* TileFeatureGraphicsObject::blinkGenerator() const
    {
        return this->tileGraphicsObject()->blinkGenerator();
    }

    QColor TileFeatureGraphicsObject::apertureRenderColor(const Openstw::SpDr::Aperture* aperture) const
    {
        // Retrieve the apertures current state.
        const auto& currentState = aperture->state();

        // We need to do special handling if the aperture is blinking.
        if (currentState.blinkMode() == Openstw::SpDr::BlinkMode::Blinking)
        {
            // If the state of the global blink timer is "lamp on", translate
            // the aperture color to a rendering color.
            if (this->blinkGenerator()->lampsOn())
            {
                return convertApertureColor(currentState.color());
            }
            else
            {
                // Otherwise, return the Off color.
                return convertApertureColor(Openstw::SpDr::ApertureColor::Off);
            }
        }
        else
        {
            // Otherwise, just translate the aperture color to a rendering
            // color directly.
            return convertApertureColor(currentState.color());
        }
    }

    bool TileFeatureGraphicsObject::apertureIsOn(const Openstw::SpDr::Aperture* aperture) const
    {
        // Retrieve the apertures current state.
        const auto& currentState = aperture->state();

        // We need to do special handling if the aperture is blinking.
        if (currentState.blinkMode() == Openstw::SpDr::BlinkMode::Blinking)
        {
            return this->blinkGenerator()->lampsOn();
        }

        // Otherwise, check whether the aperture is off.
        return !currentState.isOff();
    }
}
