#ifndef SCORE_PLAYGROUND_SERVICE_SKELETON_HPP
#define SCORE_PLAYGROUND_SERVICE_SKELETON_HPP

#include "score/mw/com/types.h"

#include <atomic>
#include <chrono>


namespace score::mw::com
{
    class ServiceSkeleton
    {
        public:
        int RunAsSkeleton (const score::mw::com::InstanceSpecifier& instance_specifier,
            const std::chrono::milliseconds cycle_time,
                      const std::size_t num_cycles);
    };
}

#endif