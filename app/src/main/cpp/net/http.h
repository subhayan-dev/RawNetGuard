/*
 * RawSysNet Framework
 * Secure syscall-based networking for Android
 *
 * Author: Subhayan Mandal
 * Created: 04-03-2026
 */

#ifndef RAWNETGUARD_HTTP_H
#define RAWNETGUARD_HTTP_H
#pragma once

#include <string>
#include <netinet/in.h>
#include <asm-generic/unistd.h>
#include <openssl/ssl.h>
#include <openssl/err.h>
#include <openssl/x509.h>
#include <openssl/pem.h>

#include "../arch/syscall.h"
#include "../cert/cacert.h"

struct RawHttpHeaders
{
    std::string user_agent;
    std::string cookie;
    std::string authorization;
    std::string accept;
    std::string content_type;
};

class RawHttp
{
private:

    static inline void guard(void* f)
    {
        CHECK_CALLER();
        DETECT_INLINE_HOOK(f);
    }

    // --------------------------
    // ARM64 hook detection
    // --------------------------
    static inline bool detect_hook(void* fn)
    {
        uint32_t ins = *(uint32_t*)fn;

        // Detect ARM64 B instruction
        if((ins & 0xFC000000) == 0x14000000)
            return true;

        return false;
    }

    // --------------------------
    // Load embedded CA bundle
    // --------------------------
    static inline bool load_embedded_ca(SSL_CTX* ctx)
    {
        BIO* bio = BIO_new_mem_buf(cacert_pem, cacert_pem_len);
        if(!bio)
            return false;

        X509_STORE* store = SSL_CTX_get_cert_store(ctx);

        while(true)
        {
            X509* cert = PEM_read_bio_X509(bio,nullptr,0,nullptr);
            if(!cert)
                break;

            X509_STORE_add_cert(store, cert);
            X509_free(cert);
        }

        BIO_free(bio);
        return true;
    }

    // --------------------------
    // OpenSSL wrappers
    // --------------------------

    static inline SSL* RSN_SSL_NEW(SSL_CTX* ctx)
    {
        guard((void*)RSN_SSL_NEW);
        if(detect_hook((void*)SSL_new))
            return nullptr;

        return SSL_new(ctx);
    }

    static inline int RSN_SSL_CONNECT(SSL* ssl)
    {
        guard((void*)RSN_SSL_CONNECT);
        if(detect_hook((void*)SSL_connect))
            return -1;

        return SSL_connect(ssl);
    }

    static inline int RSN_SSL_WRITE(SSL* ssl,const void* buf,int len)
    {
        guard((void*)RSN_SSL_WRITE);
        if(detect_hook((void*)SSL_write))
            return -1;

        return SSL_write(ssl,buf,len);
    }

    static inline int RSN_SSL_READ(SSL* ssl,void* buf,int len)
    {
        guard((void*)RSN_SSL_READ);
        if(detect_hook((void*)SSL_read))
            return -1;

        return SSL_read(ssl,buf,len);
    }

    static inline void RSN_SSL_SHUTDOWN(SSL* ssl)
    {
        if(!detect_hook((void*)SSL_shutdown))
            SSL_shutdown(ssl);
    }

    static inline void RSN_SSL_FREE(SSL* ssl)
    {
        if(!detect_hook((void*)SSL_free))
            SSL_free(ssl);
    }

    // --------------------------
    // Default headers
    // --------------------------
    static inline void append_default_headers(std::string &req)
    {
        req += "User-Agent: RawSysNet/1.0\r\n";
        req += "Accept: */*\r\n";
    }

    static inline void append_headers(std::string &req,const RawHttpHeaders* h)
    {
        if(!h)
        {
            append_default_headers(req);
            return;
        }

        if(!h->user_agent.empty())
            req += "User-Agent: " + h->user_agent + "\r\n";

        if(!h->cookie.empty())
            req += "Cookie: " + h->cookie + "\r\n";

        if(!h->authorization.empty())
            req += "Authorization: " + h->authorization + "\r\n";

        if(!h->accept.empty())
            req += "Accept: " + h->accept + "\r\n";

        if(!h->content_type.empty())
            req += "Content-Type: " + h->content_type + "\r\n";
    }

    // --------------------------
    // TCP connect
    // --------------------------
    static inline int connect_socket(uint32_t ip,int port)
    {
        int sock = RAW_SYSCALL(__NR_socket,AF_INET,SOCK_STREAM,0,0,0,0);
        if(sock < 0)
            return -1;

        struct sockaddr_in sa{};
        sa.sin_family = AF_INET;
        sa.sin_port   = htons(port);
        sa.sin_addr.s_addr = ip;

        if(RAW_SYSCALL(__NR_connect,sock,&sa,sizeof(sa),0,0,0) < 0)
        {
            RAW_SYSCALL(__NR_close,sock,0,0,0,0,0);
            return -1;
        }

        return sock;
    }

    // --------------------------
    // HTTPS core
    // --------------------------
    static inline std::string https_request(
            uint32_t ip,
            const char* host,
            const std::string& req)
    {
        guard((void*)https_request);

        int sock = connect_socket(ip,443);
        if(sock < 0)
            return "";

        SSL_library_init();
        SSL_load_error_strings();

        SSL_CTX* ctx = SSL_CTX_new(TLS_client_method());
        if(!ctx)
        {
            RAW_SYSCALL(__NR_close,sock,0,0,0,0,0);
            return "";
        }

        // Load embedded CA bundle
        load_embedded_ca(ctx);

        // Enable verification
        SSL_CTX_set_verify(ctx,SSL_VERIFY_PEER,nullptr);

        SSL* ssl = RSN_SSL_NEW(ctx);
        if(!ssl)
        {
            SSL_CTX_free(ctx);
            RAW_SYSCALL(__NR_close,sock,0,0,0,0,0);
            return "";
        }

        SSL_set_fd(ssl,sock);
        SSL_set_tlsext_host_name(ssl,host);

        if(RSN_SSL_CONNECT(ssl) != 1)
        {
            RSN_SSL_FREE(ssl);
            SSL_CTX_free(ctx);
            RAW_SYSCALL(__NR_close,sock,0,0,0,0,0);
            return "";
        }

        if(RSN_SSL_WRITE(ssl,req.c_str(),req.size()) <= 0)
        {
            RSN_SSL_SHUTDOWN(ssl);
            RSN_SSL_FREE(ssl);
            SSL_CTX_free(ctx);
            RAW_SYSCALL(__NR_close,sock,0,0,0,0,0);
            return "";
        }

        char buf[4096];
        std::string out;
        int r;

        while((r = RSN_SSL_READ(ssl,buf,sizeof(buf))) > 0)
            out.append(buf,r);

        RSN_SSL_SHUTDOWN(ssl);
        RSN_SSL_FREE(ssl);
        SSL_CTX_free(ctx);

        RAW_SYSCALL(__NR_close,sock,0,0,0,0,0);

        return out;
    }

public:

    static inline std::string https_get(
            uint32_t ip,
            const char* host,
            const char* path,
            const RawHttpHeaders* headers=nullptr)
    {
        guard((void*)https_get);

        std::string req =
                std::string("GET ") + path +
                " HTTP/1.1\r\nHost: " + host + "\r\n";

        append_headers(req,headers);
        req += "Connection: close\r\n\r\n";

        return https_request(ip,host,req);
    }

    static inline std::string https_post(
            uint32_t ip,
            const char* host,
            const char* path,
            const std::string& body,
            const RawHttpHeaders* headers=nullptr)
    {
        guard((void*)https_post);

        std::string req =
                std::string("POST ") + path +
                " HTTP/1.1\r\nHost: " + host + "\r\n";

        append_headers(req,headers);

        req += "Content-Length: " + std::to_string(body.size()) + "\r\n";
        req += "Connection: close\r\n\r\n";
        req += body;

        return https_request(ip,host,req);
    }
};

#define RAW_HTTPS_GET(ip,host,path,headers) \
    RawHttp::https_get(ip,host,path,headers)

#define RAW_HTTPS_POST(ip,host,path,body,headers) \
    RawHttp::https_post(ip,host,path,body,headers)

#endif