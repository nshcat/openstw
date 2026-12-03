#pragma once

#include <QObject>

namespace Openstw::Interlocking
{
    namespace RequestCategoryNS
    {
        Q_NAMESPACE

        // The different general categories an interlocking request can be in.
        // This is used for routing the commands to the appropiate system that
        // can handle them.
        enum class RequestCategory
        {
            // Request handled by the routing system, i.e. setting a route,
            // invalidating them (Hilfsauflösung), ..
            Routing = 0
        };

        Q_ENUM_NS(RequestCategory)
    }

    using namespace RequestCategoryNS;
}