#pragma once

#include <QObject>

namespace Openstw::Interlocking
{
    namespace RoutingRequestTypeNS
    {
        Q_NAMESPACE

        // The different types of requests directed at the routing system.
        enum class RoutingRequestType
        {
            // A request to setup a route between two signals.
            // Can be a train or shunting route.
            SetRoute = 0,
        };

        Q_ENUM_NS(RoutingRequestType)
    }

    using namespace RoutingRequestTypeNS;
}