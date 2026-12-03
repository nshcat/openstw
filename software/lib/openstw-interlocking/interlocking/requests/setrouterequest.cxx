#include "setrouterequest.hxx"

namespace Openstw::Interlocking
{
    SetRouteRequest::SetRouteRequest(RouteType type, Signal* first, Signal* second, QObject* parent)
        : RoutingRequest{RoutingRequestType::SetRoute, parent},
          m_routeType{type},
          m_firstSignal{first},
          m_secondSignal{second}
    {
    }

    RouteType SetRouteRequest::routeType() const
    {
        return this->m_routeType;
    }

    Signal* SetRouteRequest::firstSignal() const
    {
        return this->m_firstSignal;
    }

    Signal* SetRouteRequest::secondSignal() const
    {
        return this->m_secondSignal;
    }
}