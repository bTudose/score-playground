#include "assert_handler.h"

#include "score/mw/log/logging.h"

#include <iostream>
#include <thread>

namespace score::mw::com
{
    void SetupAssertHandler()
    {
        
        std::set_terminate([]() {
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
            std::abort();
        });
    }
} //score::mw:com