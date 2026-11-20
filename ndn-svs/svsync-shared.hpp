/* -*- Mode: C++; c-file-style: "gnu"; indent-tabs-mode:nil -*- */
/*
 * Copyright (c) 2012-2025 University of California, Los Angeles
 *
 * This file is part of ndn-svs, synchronization library for distributed realtime
 * applications for NDN.
 *
 * ndn-svs library is free software: you can redistribute it and/or modify it under the
 * terms of the GNU Lesser General Public License as published by the Free Software
 * Foundation, in version 2.1 of the License.
 *
 * ndn-svs library is distributed in the hope that it will be useful, but WITHOUT ANY
 * WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A
 * PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details.
 */

#ifndef NDN_SVS_SVSYNC_SHARED_HPP
#define NDN_SVS_SVSYNC_SHARED_HPP

#include "svsync-base.hpp"

namespace ndn::svs {

/**
 * @brief SVSync using shared prefix for data delivery
 *
 * Sync Interests use <grp-prefix>/s/v=3/<parameters-digest>
 * Data is produced as <grp-prefix>/d/<node-id>/t=<timestamp>/seq=<seq>
 * The timestamp component encodes the bootstrap time in Unix seconds.
 * Both prefixes use multicast strategy, so all nodes receive
 * data interests for all other nodes.
 */
class SVSyncShared : public SVSyncBase
{
public:
  SVSyncShared(const Name& grpPrefix,
               const NodeID& id,
               ndn::Face& face,
               const UpdateCallback& updateCallback,
               const SecurityOptions& securityOptions = SecurityOptions::DEFAULT,
               std::shared_ptr<DataStore> dataStore = DEFAULT_DATASTORE,
               std::optional<BootstrapTime> bootstrapTime = std::nullopt)
    : SVSyncBase(Name(grpPrefix).append("s"),
                 Name(grpPrefix).append("d"),
                 id,
                 face,
                 updateCallback,
                 securityOptions,
                 std::move(dataStore),
                 bootstrapTime)
  {
  }

  Name
  getDataName(const NodeID& nid, const BootstrapTime& bootstrapTime, const SeqNo& seqNo) override
  {
    return Name(m_dataPrefix)
      .append(nid)
      .append(name::Component::fromNumber(bootstrapTime, ndn::tlv::TimestampNameComponent))
      .appendSequenceNumber(seqNo);
  }

  /** @brief Set whether data of other nodes is also cached and served */
  void setCacheAll(bool val)
  {
    m_cacheAll = val;
  }

private:
  bool shouldCache(const Data&) const override
  {
    return m_cacheAll;
  }

private:
  bool m_cacheAll = false;
};

} // namespace ndn::svs

#endif // NDN_SVS_SVSYNC_SHARED_HPP
