#pragma once

#include "request.hxx"
#include "routingrequesttype.hxx"

namespace Openstw::Interlocking
{
    // Base class for requests directed at the routing system.
    class RoutingRequest : public Request
    {
        Q_OBJECT

    public:
        // Base class constructor for all routing requests.
        explicit RoutingRequest(RoutingRequestType type, QObject* parent = nullptr);

    public:
        // Specific type of this routing request.
        RoutingRequestType type() const;

    protected:
        // Specific type of this routing request.
        RoutingRequestType m_type;
    };
}
