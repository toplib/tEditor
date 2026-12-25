#pragma once

#include "utils/GUID.h"

namespace lc::resources {
template <typename T> class ResourceHandle {
public:
  ResourceHandle() = default;
  explicit ResourceHandle(GUID guid) : m_guid(guid) {}
  GUID getGUID() const { return m_guid; }
  bool isValid() const { return !isNullGUID(m_guid); }

private:
  GUID m_guid;
};
} // namespace lc::resources
