#include "service_proxy.h"

#include "score/mw/com/impl/generic_proxy.h"
#include "score/mw/com/impl/generic_proxy_event.h"
#include "score/mw/com/impl/handle_type.h"

#include "score/mw/com/types.h"

#include "score/concurrency/notification.h"

#include "datatypes.h"

using namespace std::chrono_literals;

namespace score::mw::com
{
    std::atomic<bool> running_service{true};

    void handle_sigint(int)
    {
        running_service = false;
    }

    std::ostream& operator<<(std::ostream& stream, const InstanceSpecifier& instance_specifier)
    {
        stream << instance_specifier.ToString();
        return stream;
    }

    template <typename T>
    void ToStringImpl(std::ostream& o, T t)
    {
        o << t;
    }

    template <typename T, typename... Args>
    void ToStringImpl(std::ostream& o, T t, Args... args)
    {
        ToStringImpl(o, t);
        ToStringImpl(o, args...);
    }

    template <typename... Args>
    std::string ToString(Args... args)
    {
        std::ostringstream oss;
        ToStringImpl(oss, args...);
        return oss.str();
    }

    template <typename ProxyType = ServiceInterfaceProxy>
    score::Result<impl::HandleType> GetHandleFromSpecifier(const InstanceSpecifier& instance_specifier)
    {
        std::cout << ToString(instance_specifier, ": Running as proxy, looking for services\n");
        ServiceHandleContainer<impl::HandleType> handles{};
        do
        {
            auto handles_result = ProxyType::FindService(instance_specifier);
            if (!handles_result.has_value())
            {
                return MakeUnexpected<impl::HandleType>(std::move(handles_result.error()));
            }
            handles = std::move(handles_result).value();
            if (handles.size() == 0)
            {
                std::this_thread::sleep_for(500ms);
            }
        } while (handles.size() == 0);

        std::cout << ToString(instance_specifier, ": Found service, instantiating proxy\n");
        return handles.front();
    }

    int ServiceProxy::RunAsProxy (const score::mw::com::InstanceSpecifier& instance_specifier,
                                            const std::chrono::milliseconds cycle_time,
                                            const std::size_t num_cycles)
    {

        auto handle_result = GetHandleFromSpecifier(instance_specifier);
        if (!handle_result.has_value())
        {
            std::cerr << "Unable to find service: " << instance_specifier
                      << ". Failed with error: " << handle_result.error() << ", bailing!\n";
            return EXIT_FAILURE;
        }

        auto handle = handle_result.value();

        auto proxy_result = ServiceInterfaceProxy::Create(std::move(handle));
        if (!proxy_result.has_value())
        {
            std::cerr << "Unable to construct proxy: " << proxy_result.error() << ", bailing!\n";
            return EXIT_FAILURE;
        }

        auto& proxy = proxy_result.value();

        score::mw::log::LogInfo() << "Starting to receive data";

        concurrency::Notification event_received;
        
        proxy.Event1_.SetReceiveHandler([&event_received, &instance_specifier, &proxy]() {
            score::mw::log::LogInfo() << "Recevied new data";

                        // Retrieve new samples with callback
            auto result = proxy.Event1_.GetNewSamples(
            [](score::mw::com::SamplePtr<Playground> sample) {
                if (sample) {
                // Process sample data
                score::mw::log::LogInfo() << "Value received:" << sample->dummy_data;
            }
            },
        1  // Maximum 1 samples per call
        );
            event_received.notify();
        });

        proxy.Event1_.Subscribe(10U);


        

        while(running_service)
        {


            std::this_thread::sleep_for(cycle_time);
        }
    }
}