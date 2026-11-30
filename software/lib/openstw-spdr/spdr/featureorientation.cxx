#include "featureorientation.hxx"

namespace Openstw::SpDr
{
    FeatureOrientation invertOrientation(const FeatureOrientation orientation)
    {
        if (orientation == FeatureOrientation::Forward)
        {
            return FeatureOrientation::Backward;
        }
        else
        {
            return FeatureOrientation::Forward;
        }
    }
}
