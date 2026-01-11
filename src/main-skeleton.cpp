#include "score/mw/log/logging.h"
#include "assert_handler.h"
#include "service_skeleton.h"

#include "score/mw/com/runtime.h"

#include <chrono>

using namespace std::chrono_literals;

int main (const int argc, const char** argv)
{
    score::mw::com::SetupAssertHandler();

    score::mw::com::runtime::RuntimeConfiguration config{"/home/bogdan/source/score_playground/src/etc/mw_com_config.json"};

    score::mw::com::runtime::InitializeRuntime(config);

    score::mw::log:: LogInfo() << "Hello World!";

    const auto instance_specifier_result = score::mw::com::InstanceSpecifier::Create("score/Playground");
    score::mw::com::ServiceSkeleton skeleton{};

    if (!instance_specifier_result.has_value())
    {
        score::mw::log::LogError() << "Invalid instance specifier, terminating.";
        return EXIT_FAILURE;
    }

    const auto& instance_specifier = instance_specifier_result.value();

    return skeleton.RunAsSkeleton(instance_specifier, 500ms, 50U);
}