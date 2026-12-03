#include "routingsystem.hxx"

namespace Openstw::Interlocking
{
    RoutingSystem::RoutingSystem(QObject* parent)
        : QObject{parent}
    {
    }

    void RoutingSystem::handleRequest(RoutingRequest* request)
    {
        // XXX
        request->deny(RequestDenialReason::NotImplemented);
    }
}