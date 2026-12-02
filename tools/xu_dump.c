// Read-only dump of the Elgato 4K S vendor extension unit (UVC XU, unit 3, 24 controls).
// Sends only GET_* requests (GET_LEN/GET_INFO/GET_CUR/GET_MIN/GET_MAX/GET_DEF). Never sends SET_CUR.
#include <libusb.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#define VID 0x0fd9
#define PID 0x00af
#define VC_IFACE 0
static int get(libusb_device_handle *h,int unit,int req,int sel,uint8_t *b,int len){
    return libusb_control_transfer(h,0xA1,req,sel<<8,(unit<<8)|VC_IFACE,b,len,1000);
}
static void hex(const char *t,const uint8_t *b,int n){ printf(" %s=",t); if(n<0){printf("ERR(%d)",n);return;} for(int i=0;i<n;i++) printf("%02x",b[i]); }
int main(int argc,char**argv){
    libusb_context *ctx; if(libusb_init(&ctx)) return 1;
    libusb_device_handle *h=libusb_open_device_with_vid_pid(ctx,VID,PID);
    if(!h){ printf("OPEN_FAILED\n"); return 1; }
    printf("opened 0fd9:00af; kernel driver active on VC iface: %d\n",libusb_kernel_driver_active(h,VC_IFACE));
    int units[]={3,2,1,4}; // 3 = extension unit; 2 = processing unit; 1 = camera terminal; 4 = output terminal (for reference)
    for(int ui=0;ui<4;ui++){ int u=units[ui]; int max=(u==3)?32:(u==2?20:4);
        printf("== unit %d\n",u);
        for(int s=1;s<=max;s++){
            uint8_t lb[2]={0}, info[1]={0}, buf[1024];
            int rl=get(h,u,0x85,s,lb,2); int ri=get(h,u,0x86,s,info,1);
            if(rl<0 && ri<0) { if(u==3 && s<=24) printf("sel %2d: no answer (len %d info %d)\n",s,rl,ri); continue; }
            int len = rl==2 ? (lb[0]|lb[1]<<8) : 0; if(len<=0||len>1024) len = (u==3)?0:2;
            printf("sel %2d: len=%d info=%02x",s,rl==2?(lb[0]|lb[1]<<8):-1,ri==1?info[0]:0xff);
            if(len>0){
                int r=get(h,u,0x81,s,buf,len); hex("CUR",buf,r);
                r=get(h,u,0x87,s,buf,len); hex("DEF",buf,r);
                r=get(h,u,0x82,s,buf,len); hex("MIN",buf,r);
                r=get(h,u,0x83,s,buf,len); hex("MAX",buf,r);
            }
            printf("\n");
        }
    }
    libusb_close(h); libusb_exit(ctx); printf("done\n"); return 0;
}
