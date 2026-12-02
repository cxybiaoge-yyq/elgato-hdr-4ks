// Elgato 4K S settings over HID reports on interface 7 (protocol documented by the elgato4k-linux project, github.com/13bm/elgato4k-linux).
//   ks_ctl status        read firmware version, HDR tone mapping, colour range, EDID mode, scaler (read only)
//   ks_ctl tonemap off   turn the card's HDR->SDR tone mapping off (card then passes HDR through)
//   ks_ctl tonemap on    turn it back on (factory behaviour)
#include <libusb.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>
#define VID 0x0fd9
#define PID 0x00af
#define HID_IFACE 7
#define PKT 255
static libusb_device_handle *h; static int claimed=0;
static int set_report(uint8_t *p){ return libusb_control_transfer(h,0x21,0x09,0x0206,HID_IFACE,p,PKT,1000); }
static int get_report(uint8_t *p){ return libusb_control_transfer(h,0xA1,0x01,0x0106,HID_IFACE,p,PKT,1000); }
static int try_claim(void){
    if(claimed) return 0;
    if(libusb_kernel_driver_active(h,HID_IFACE)==1){ int r=libusb_detach_kernel_driver(h,HID_IFACE); fprintf(stderr,"detach HID iface: %s\n",r?libusb_error_name(r):"ok"); }
    int r=libusb_claim_interface(h,HID_IFACE); fprintf(stderr,"claim HID iface: %s\n",r?libusb_error_name(r):"ok"); if(!r) claimed=1; return r;
}
static int rd(uint8_t sub,int len,uint8_t *out){
    uint8_t p[PKT]={0}; p[0]=0x06; p[1]=0x55; p[2]=sub; p[3]=len;
    int r=set_report(p); if(r<0){ try_claim(); r=set_report(p); } if(r<0){ printf("  read 0x%02x: request failed %s\n",sub,libusb_error_name(r)); return -1; }
    usleep(20000);
    uint8_t b[PKT]={0}; b[0]=0x06; r=get_report(b); if(r<0){ printf("  read 0x%02x: GET_REPORT failed %s\n",sub,libusb_error_name(r)); return -1; }
    printf("  sub 0x%02x (%d bytes back):",sub,r); for(int i=0;i<r&&i<1+len+3;i++) printf(" %02x",b[i]); printf("\n");
    if(r>1) memcpy(out,b+1,len<r-1?len:r-1); return r-1;
}
static void status(void){
    uint8_t v[16]={0};
    printf("firmware:\n"); rd(0x02,8,v);
    printf("HDR tone mapping (00=off 01=on):\n"); rd(0x0a,1,v);
    printf("colour range:\n"); rd(0x0b,1,v);
    printf("EDID mode:\n"); rd(0x12,1,v);
    printf("video scaler:\n"); rd(0x19,1,v);
    printf("audio input:\n"); rd(0x08,1,v);
}
int main(int argc,char**argv){
    libusb_context *ctx; if(libusb_init(&ctx)) return 1;
    h=libusb_open_device_with_vid_pid(ctx,VID,PID); if(!h){ printf("OPEN_FAILED (4K S not found)\n"); return 1; }
    int rc=0;
    if(argc>=2 && !strcmp(argv[1],"status")) status();
    else if(argc>=3 && !strcmp(argv[1],"tonemap") && (!strcmp(argv[2],"on")||!strcmp(argv[2],"off"))){
        uint8_t val=!strcmp(argv[2],"on")?1:0, v[4]={0xee};
        printf("before:\n"); int n=rd(0x0a,1,v);
        if(n<1){ printf("could not read current state; NOT writing.\n"); rc=2; }
        else {
            uint8_t p[PKT]={0}; p[0]=0x06; p[1]=0x06; p[2]=0x06; p[3]=0x55; p[4]=0x02; p[5]=0x0a; p[6]=val;
            int r=set_report(p); printf("write tonemap=%d: %s\n",val,r<0?libusb_error_name(r):"sent");
            usleep(300000); printf("after:\n"); rd(0x0a,1,v);
        }
    } else if(argc>=3 && !strcmp(argv[1],"scaler") && (!strcmp(argv[2],"on")||!strcmp(argv[2],"off"))){
        // video scaler (sub-command 0x19, documented by elgato4k-linux). Reads are unreliable on this card, so just write.
        uint8_t val=!strcmp(argv[2],"on")?1:0; uint8_t p[PKT]={0}; p[0]=0x06; p[1]=0x06; p[2]=0x06; p[3]=0x55; p[4]=0x02; p[5]=0x19; p[6]=val;
        int r=set_report(p); if(r<0){ try_claim(); r=set_report(p); }
        printf("write scaler=%d: %s\n",val,r<0?libusb_error_name(r):"sent"); usleep(300000);
    } else { printf("usage: ks_ctl status | tonemap on|off | scaler on|off\n"); rc=2; }
    if(claimed){ libusb_release_interface(h,HID_IFACE); libusb_attach_kernel_driver(h,HID_IFACE); }
    libusb_close(h); libusb_exit(ctx); return rc;
}
