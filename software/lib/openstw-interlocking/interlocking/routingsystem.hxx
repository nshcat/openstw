#pragma once

#include <QList>
#include <QObject>

#include "route.hxx"
#include "routingrequest.hxx"

namespace Openstw::Interlocking
{
    // Class that handles routing requests and manages active routes.
    class RoutingSystem : public QObject
    {
        Q_OBJECT

    public:
        // Create new routing system instance.
        explicit RoutingSystem(QObject* parent = nullptr);

    public slots:
        // Handle a routing request.
        void handleRequest(Openstw::Interlocking::RoutingRequest* request);

    protected:
        // All routes that are currently known to the routing system.
        QList<Route*> m_routes{};
    };

}
