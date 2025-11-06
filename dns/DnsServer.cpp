#include "DnsServer.h"

DnsServer::DnsServer(boost::asio::io_context &io_context, unsigned short port)
    : socket_(io_context, boost::asio::ip::udp::endpoint(boost::asio::ip::udp::v4(), port)) {
    start_receive();
}

void DnsServer::start_receive() {
    socket_.async_receive_from(
        boost::asio::buffer(recv_buffer_), remote_endpoint_,
        [this](const boost::system::error_code &error, std::size_t bytes_transferred) {
            if (!error) {
                handle_request(bytes_transferred);
            }
            start_receive();
        });
}

void DnsServer::handle_request(std::size_t bytes_transferred) {
    

    // 1. Parse the incoming DNS packet from recv_buffer_
    // ...
    // 2. Extract the domain name from the question section
    std::string domain_name = "example.com"; // Placeholder

    // 3. Perform a lookup for the domain name
    std::string ip_address;
    if (records_.count(domain_name)) {
        ip_address = records_[domain_name];
    } else {
        // Forward the query or return an NXDOMAIN response
        // ...
    }

    // 4. Construct the DNS response packet
    // ...
    // 5. Send the response to the client
    // ...
}
