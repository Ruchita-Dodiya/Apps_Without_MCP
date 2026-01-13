#include "../include/resource.h"

namespace ResourceManager {

Resource::Resource(const std::string& identifier)
    : identifier_(identifier), acquired_(false) {
}

} // namespace ResourceManager
