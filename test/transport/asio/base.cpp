/*
 * Copyright (c) 2014, Peter Thorson. All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *     * Redistributions of source code must retain the above copyright
 *       notice, this list of conditions and the following disclaimer.
 *     * Redistributions in binary form must reproduce the above copyright
 *       notice, this list of conditions and the following disclaimer in the
 *       documentation and/or other materials provided with the distribution.
 *     * Neither the name of the WebSocket++ Project nor the
 *       names of its contributors may be used to endorse or promote products
 *       derived from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED. IN NO EVENT SHALL PETER THORSON BE LIABLE FOR ANY
 * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
 * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *
 */
//#define BOOST_TEST_DYN_LINK
#define BOOST_TEST_MODULE transport_asio_base
#include <boost/test/unit_test.hpp>

#include <iostream>

#include <websocketpp/transport/asio/base.hpp>
#include <websocketpp/common/asio.hpp>
#include <websocketpp/common/functional.hpp>

BOOST_AUTO_TEST_CASE( blank_error ) {
    websocketpp::lib::error_code ec;

    BOOST_CHECK( !ec );
}

BOOST_AUTO_TEST_CASE( asio_error ) {
    using websocketpp::transport::asio::error::make_error_code;
    using websocketpp::transport::asio::error::general;

    websocketpp::lib::error_code ec = make_error_code(general);

    BOOST_CHECK( ec == general );
    BOOST_CHECK( ec.value() == 1 );
}

void mark_called(bool * called) {
    *called = true;
}

BOOST_AUTO_TEST_CASE( asio_post ) {
    websocketpp::lib::asio::io_service service;
    bool called = false;
    websocketpp::lib::asio::post(service,
        websocketpp::lib::bind(&mark_called, &called));
    BOOST_CHECK( !called );
    service.run();
    BOOST_CHECK( called );
}

BOOST_AUTO_TEST_CASE( steady_timer_expiry ) {
    namespace asio = websocketpp::lib::asio;
    asio::io_service service;
    asio::steady_timer future(service, asio::milliseconds(60000));
    asio::steady_timer past(service, asio::milliseconds(-1));
    BOOST_CHECK( !asio::timer_expired(future) );
    BOOST_CHECK( asio::timer_expired(past) );
}
