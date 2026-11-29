#include "raf_http_scan.h"
#include <limits.h>
#include <stdio.h>
int main(void) {
    static const unsigned char alphabet[]={65,0,13,10};
    unsigned char b[8];
    unsigned n,code,split,limit,i,checks=0;
    for(n=0;n<=7;n++) for(code=0;code<(1u<<(2*n));code++) {
        for(i=0;i<n;i++) b[i]=alphabet[(code>>(2*i))&3u];
        for(limit=1;limit<=8;limit++) for(split=0;split<=n;split++) {
            struct raf_http_stream s;
            unsigned want=777u,got=777u,sticky=777u;
            int expected=raf_http_scan_l0(b,n,limit,&want);
            if(raf_http_stream_init(&s,limit)!=RAF_HTTP_NEED_MORE) return 1;
            int first=raf_http_stream_feed(&s,b,split,&got);
            if(first!=RAF_HTTP_FOUND && got!=777u) return 2;
            int actual=raf_http_stream_feed(&s,b+split,n-split,&got);
            if(actual!=expected || got!=want || s.scanned>limit || s.scanned>n) return 3;
            if(raf_http_stream_feed(&s,b,0,&sticky)!=actual || sticky!=want) return 4;
            checks++;
        }
    }
    struct raf_http_stream s;
    unsigned off=777u;
    if(raf_http_stream_init(&s,UINT_MAX)!=RAF_HTTP_NEED_MORE) return 5;
    s.scanned=UINT_MAX-1u;
    b[0]='A';
    if(raf_http_stream_feed(&s,b,1,&off)!=RAF_HTTP_TOO_LONG || s.scanned!=UINT_MAX || off!=777u) return 6;
    if(raf_http_stream_init(&s,0)!=RAF_HTTP_BAD_ARGUMENT || s.limit!=UINT_MAX) return 7;
    if(raf_http_stream_feed(&s,0,0,&off)!=RAF_HTTP_BAD_ARGUMENT || off!=777u) return 8;
    printf("PASS_SCOPED split_cases=%u boundary_cases=4\n",checks);
    return 0;
}
