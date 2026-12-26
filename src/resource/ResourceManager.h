#pragma once

#include "resource/Resource.h"
#include "resource/ResourceHandle.h"
#include "utils/GUID.h"
#include <filesystem>
#include <memory>
#include <typeindex>
#include <unordered_map>

namespace lc::resources {

struct ResourceSlot {
  std::type_index type = typeid(void);
  std::filesystem::path path;
  std::shared_ptr<Resource> data;
};

class ResourceManger {
public:
  ResourceManger();
  ~ResourceManger() = default;

  template <typename T, typename... Args>
  ResourceHandle<T> request(std::filesystem::path path, Args &&...args);
  template <typename T> T *get(ResourceHandle<T> handle);
  template <typename T> void release(ResourceHandle<T> &handle);

private:
  std::unordered_map<GUID, ResourceSlot> m_slots = {};
  std::unordered_map<GUID, int> m_slotUsers = {};
  std::unordered_map<std::filesystem::path, GUID> m_lookup = {};
};
} // namespace lc::resources

#include "ResourceManager.inl"
