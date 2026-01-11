#include <iostream>

#include "score/mw/com/types.h"


namespace score::mw::com
{
    struct Playground
    {
        Playground() = default;

        Playground(Playground&&) = default;

        Playground(const Playground&) = default;

        Playground& operator=(Playground&&) = default;

        Playground& operator=(const Playground&) = default;

        std::uint32_t dummy_data;
    };

    template <typename Trait>
    class ServiceInterfaceGenerated : public Trait::Base
    {
    public:
        using Trait::Base::Base;
        
        typename Trait::template Event<Playground> Event1_{*this, "Event1"};
    };

    using ServiceInterfaceSkeleton = AsSkeleton<ServiceInterfaceGenerated>;

    using ServiceInterfaceProxy = AsProxy<ServiceInterfaceGenerated>;
}