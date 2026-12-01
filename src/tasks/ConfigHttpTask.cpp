#include "tasks.h"

#include "http_server.h"

namespace conveyor_bootstrap {

void ConfigHttpTask(void* /*parameter*/) {
    StartBootstrapHttpServer();
}

}  // namespace conveyor_bootstrap
