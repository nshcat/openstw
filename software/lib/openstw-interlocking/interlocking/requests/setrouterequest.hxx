#pragma once

#include "../elements/signal.hxx"

#include "../routetype.hxx"
#include "../routingrequest.hxx"

namespace Openstw::Interlocking
{
    // Request to the routing system to setup a route of a specific type
    // between two signals.
    class SetRouteRequest : public RoutingRequest
    {
        Q_OBJECT

    public:
        // Create new command that sets up a route of given type between the given two signals.
        explicit SetRouteRequest(RouteType type, Signal* first, Signal* second, QObject* parent = nullptr);

    public:
        // The type of route to set up.
        RouteType routeType() const;

        // The first signal that defines the route.
        Signal* firstSignal() const;

        // The second signal that defines the route.
        Signal* secondSignal() const;

    public:
        // The type of route to set up.
        RouteType m_routeType;

        // The first signal that defines the route.
        Signal* m_firstSignal;

        // The second signal that defines the route.
        Signal* m_secondSignal;
    };

}