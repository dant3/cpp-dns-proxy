#pragma once

#include <map>
#include <boost/asio/io_context.hpp>
#include <boost/asio/ip/udp.hpp>


class DnsServer {
public:
    DnsServer(boost::asio::io_context& io_context, unsigned short port);

private:
    void start_receive();
    void handle_request(std::size_t bytes_transferred);

    boost::asio::ip::udp::socket socket_;
    boost::asio::ip::udp::endpoint remote_endpoint_;
    std::array<char, 512> recv_buffer_;
    std::map<std::string, std::string> records_; // Simple local database
};
