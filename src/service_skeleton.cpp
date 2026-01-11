#include "service_skeleton.h"

#include "score/mw/com/impl/generic_proxy.h"
#include "score/mw/com/impl/generic_proxy_event.h"

#include "score/mw/com/impl/handle_type.h"
#include "score/mw/com/types.h"

#include "datatypes.h"

namespace score::mw::com
{
    std::atomic<bool> running_service{true};

    void handle_sigint(int)
    {
        running_service = false;
    }

    int ServiceSkeleton::RunAsSkeleton (const score::mw::com::InstanceSpecifier& instance_specifier,
                                            const std::chrono::milliseconds cycle_time,
                                            const std::size_t num_cycles)
    {
        auto skeleton_result = ServiceInterfaceSkeleton::Create(instance_specifier);

        if (!skeleton_result.has_value())
        {
            score::mw::log::LogError() << "Unable to construct skeleton: " << skeleton_result.error() << ", bailing!\n";
            return EXIT_FAILURE;
        }

        auto& skeleton = skeleton_result.value();

        const auto offer_result = skeleton.OfferService();

        if (!offer_result.has_value())
        {
            score::mw::log::LogError() << "Unable to offer service for skeleton: " << offer_result.error() << ", bailing!\n";
            return EXIT_FAILURE;
        }

        score::mw::log::LogInfo() << "Starting to send data\n";

        while(running_service)
        {
            auto sample_result = skeleton.Event1_.Allocate();
            if(!sample_result.has_value())
            {
                score::mw::log::LogError() << "Unable to allocate memory: " << sample_result.error();
            }

            auto sample = std::move(sample_result).value();

            sample->dummy_data = 42U;

            auto send_result = skeleton.Event1_.Send(std::move(sample));

            if (send_result.has_value()) {
                //score::mw::log::LogInfo() << "SentData";
            }

            std::this_thread::sleep_for(cycle_time);
        }
    }
}