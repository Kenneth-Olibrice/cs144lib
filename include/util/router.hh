#ifndef ROUTER_IMPL_HH
#define ROUTER_IMPL_HH

#include "exception.hh"
#include "network_interface.hh"

#include <optional>

struct RouteInfo
{
  uint32_t route_prefix_ {};
  size_t interface_num_ {};
  std::optional<Address> next_hop_ {};
  uint8_t prefix_length_ {};
};

using RouteInfo = struct RouteInfo;

// \brief A router that has multiple network interfaces and
// performs longest-prefix-match routing between them.
class Router
{
public:
  // Add an interface to the router
  // \param[in] interface an already-constructed network interface
  // \returns The index of the interface after it has been added to the router
  size_t add_interface( std::shared_ptr<NetworkInterface> interface )
  {
    interfaces_.push_back( notnull( "add_interface", std::move( interface ) ) );
    return interfaces_.size() - 1;
  }

  // Access an interface by index
  std::shared_ptr<NetworkInterface> interface( const size_t N ) { return interfaces_.at( N ); }

  // Add a route (a forwarding rule)
  void add_route( uint32_t route_prefix,
                  uint8_t prefix_length,
                  std::optional<Address> next_hop,
                  size_t interface_num );

  // Route packets between the interfaces
  void route();

private:
  // The router's collection of network interfaces
  std::vector<std::shared_ptr<NetworkInterface>> interfaces_ {};

  // Take advantage of the fact that all matches must share a prefix,
  // so group prefixes into "buckets" and only examine buckets
  // when we know there is at least one match.
  std::vector<RouteInfo> routes_ {};

  static bool match( const uint32_t& addr1, const uint32_t& addr2, const uint8_t& prefix_len );
  std::optional<std::reference_wrapper<RouteInfo>> longest_prefix_match( const InternetDatagram& dgram );
};

#endif