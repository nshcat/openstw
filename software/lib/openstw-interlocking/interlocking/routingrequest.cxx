#include "routingrequest.hxx"

namespace Openstw::Interlocking
{
    RoutingRequest::RoutingRequest(RoutingRequestType type, QObject* parent)
        : Request{RequestCategory::Routing, parent}, m_type{type}
    {
    }

    RoutingRequestType RoutingRequest::type() const
    {
        return this->m_type;
    }
}