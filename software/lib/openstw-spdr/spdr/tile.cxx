#include "tile.hxx"

namespace Openstw
{
    namespace SpDr
    {

        Tile::Tile(const TileLocation& location, QObject* parent)
            : QObject{parent}, m_location{location}
        {
        }

        const TileLocation& Tile::location() const
        {
            return this->m_location;
        }

        QSpan<const FeatureLayer* const> Tile::layers() const
        {
            return {this->m_featureLayers};
        }

        void Tile::addLayer(FeatureLayer* layer)
        {
            this->m_featureLayers.append(layer);

            layer->setParent(this);

            // Forward any button signals emitted by the feature layer
            // to our own button state change signal.
            // clang-format off
            connect(layer, &FeatureLayer::buttonStateChanged,
                    this, [this](const Button* button, ButtonState newState)
                    {
                        emit this->buttonStateChanged(button, newState);
                    });
            // clang-format on
        }
    }
}
