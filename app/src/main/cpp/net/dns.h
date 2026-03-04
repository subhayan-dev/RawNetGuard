/*
 * RawSysNet Framework
 * Secure syscall-based networking for Android
 *
 * Author: Subhayan Mandal
 * Created: 04-03-2026
 */

#ifndef RAWNETGUARD_DNS_H
#define RAWNETGUARD_DNS_H
#pragma once
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdint.h>
#include <asm-generic/unistd.h>
#include <string.h>
#include "../arch/syscall.h"
#include "memory.h"

static inline uint32_t raw_dns_resolve(const char* host)
{
    if(!CHECK_CALLER())
        return -1;

    // if inline hook is detected then it will directly crash
    bool hook = DETECT_INLINE_HOOK((void*)raw_dns_resolve);
    if(hook)
    {
        return -1;
    }

    int sock = RAW_SYSCALL(__NR_socket, AF_INET, SOCK_DGRAM, 0,0,0,0);

    struct sockaddr_in dns{};
    dns.sin_family = AF_INET;
    dns.sin_port = htons(53);
    inet_pton(AF_INET,"1.1.1.1",&dns.sin_addr);

    unsigned char query[512]={0};

    query[0]=0x12;
    query[1]=0x34;
    query[2]=1;
    query[5]=1;

    int offset=12;

    const char* p=host;

    while(*p)
    {
        const char* dot=strchr(p,'.');
        int len=dot?dot-p:strlen(p);

        query[offset++]=len;

        for(int i=0;i<len;i++)
            query[offset++]=p[i];

        if(!dot)break;
        p=dot+1;
    }

    query[offset++]=0;
    query[offset++]=0;
    query[offset++]=1;
    query[offset++]=0;
    query[offset++]=1;

    RAW_SYSCALL(__NR_sendto,sock,query,offset,0,&dns,sizeof(dns));

    unsigned char resp[512];
    struct sockaddr_in from;
    socklen_t fromlen=sizeof(from);

    int len=RAW_SYSCALL(__NR_recvfrom,sock,resp,sizeof(resp),0,&from,&fromlen);

    RAW_SYSCALL(__NR_close,sock,0,0,0,0,0);

    if(len<0)return 0;

    int i=12;

    while(resp[i]!=0)
        i+=resp[i]+1;

    i+=5;

    while(i<len)
    {
        if(resp[i]==0xC0)
            i+=2;
        else
        {
            while(resp[i]!=0)
                i+=resp[i]+1;
            i++;
        }

        int type=(resp[i]<<8)|resp[i+1];
        int rdlen=(resp[i+8]<<8)|resp[i+9];

        i+=10;

        if(type==1 && rdlen==4)
        {
            uint32_t ip;
            raw_memcpy(&ip,&resp[i],4);
            return ip;
        }

        i+=rdlen;
    }

    return 0;
}

#endif //RAWNETGUARD_DNS_H
