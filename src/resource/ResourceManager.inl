#pragma once

#include "ResourceManager.h"
#include <spdlog/spdlog.h>

namespace lc::resources {

template <typename T, typename... Args>
ResourceHandle<T> ResourceManger::request(std::filesystem::path path,
                                          Args &&...args) {
  if (m_lookup.contains(path)) {
    GUID lookupGUID = m_lookup.at(path);
    m_slotUsers.at(lookupGUID)++;
    return ResourceHandle<T>(lookupGUID);
  }

  ResourceSlot slot = {.type = typeid(T),
                       .path = path,
                       .data = std::shared_ptr<Resource>(
                           new T(path, std::forward<Args>(args)...))};

  GUID guid = randomGUID();
  while (m_slots.contains(guid)) {
    guid = randomGUID();
  }

  m_slots.emplace(guid, slot);
  m_slotUsers.emplace(guid, 1);
  m_lookup.emplace(path, guid);

  return ResourceHandle<T>(guid);
}

template <typename T> T *ResourceManger::get(ResourceHandle<T> handle) {
  if (!m_slots.contains(handle.getGUID())) {
    spdlog::error("Failed to ResourceManager::get() because resource handle "
                  "was invalid! Resource GUID: {}",
                  guidToString(handle.getGUID()));
    throw std::runtime_error(
        "Failed to ResourceManager::get() because resource handle was invalid");
  }

  return static_cast<T *>(m_slots.at(handle.getGUID()).data.get());
}

template <typename T> void ResourceManger::release(ResourceHandle<T> &handle) {
  if (!m_slots.contains(handle.getGUID())) {
    spdlog::error(
        "Failed to ResourceManager::release() because resource handle "
        "was invalid! Resource GUID: {}",
        guidToString(handle.getGUID()));
    throw std::runtime_error("Failed to ResourceManager::release() because "
                             "resource handle was invalid");
  }

  m_slotUsers.at(handle.getGUID())--;
  if (m_slotUsers.at(handle.getGUID()) != 0)
    return;

  std::filesystem::path path = m_slots.at(handle.getGUID()).path;
  m_lookup.erase(path);
  m_slotUsers.erase((handle.getGUID()));
  m_slots.erase(handle.getGUID());
}

} // namespace lc::resources
