#pragma once
// Read-only inventory, deliberately not a change to the USB mount admission policy.
#include "install_log.h"
#include "path_info.h"
#include "skynet_storage.h"
#include <orbis/libkernel.h>
#include <dirent.h>
#include <cstring>
#include <string>

static inline void skynetUsbInventory(){
    installLog("SKYNET V006A USB inventory BEGIN");
    typedef int (*FsQuery)(int,void*);
    FsQuery query=nullptr;
    OrbisKernelModule modules[256]={};size_t count=0;
    int mr=sceKernelGetModuleList(modules,256,&count);
    if(!mr){
        for(size_t i=0;i<count&&i<256;i++){
            OrbisKernelModuleInfo info={};info.size=sizeof info;
            if(sceKernelGetModuleInfo(modules[i],&info))continue;
            info.name[sizeof info.name-1]=0;
            const char *name=strrchr(info.name,'/');name=name?name+1:info.name;
            if(strncmp(name,"libkernel",9))continue;
            void *symbol=nullptr;
            int dr=sceKernelDlsym(modules[i],"_fstatfs",&symbol);
            if(!dr&&symbol){query=reinterpret_cast<FsQuery>(symbol);break;}
        }
    }
    installLog("SKYNET V006A USB fsquery module_rc=0x%08x resolved=%d",(unsigned)mr,query!=nullptr);
    errno=0;DIR *dir=opendir("/mnt");int de=errno;
    installLog("SKYNET V006A /mnt opendir=%d errno=%d",dir!=nullptr,de);
    if(dir){unsigned n=0;while(auto *entry=readdir(dir)){if(n++>=128)break;if(!strncmp(entry->d_name,"usb",3))installLog("SKYNET V006A /mnt entry=%s",entry->d_name);}closedir(dir);}
    for(int i=-1;i<8;i++){
        const std::string p=i<0?"/mnt":"/mnt/usb"+std::to_string(i);
        struct stat st={};errno=0;int sr=portalPathInfo(p.c_str(),&st),se=errno;
        installLog("SKYNET V006A path=%s path_rc=%d errno=%d mode=0%o dev=%llu",p.c_str(),sr,se,(unsigned)st.st_mode,(unsigned long long)st.st_dev);
        errno=0;int fd=open(p.c_str(),O_RDONLY|O_NOFOLLOW|O_NONBLOCK),oe=errno;
        installLog("SKYNET V006A path=%s open_fd=%d errno=%d",p.c_str(),fd,oe);
        if(fd<0)continue;
        if(query){
            struct {uint64_t before[8], raw[512], after[8];} buffer;
            memset(&buffer,0xa5,sizeof buffer);errno=0;
            installLog("SKYNET V006A path=%s fstatfs BEGIN",p.c_str());
            int rc=query(fd,buffer.raw),e=errno;
            auto raw=reinterpret_cast<const unsigned char*>(buffer.raw);
            size_t extent=0,guard=0;
            for(size_t j=0;j<sizeof buffer.raw;j++)if(raw[j]!=0xa5)extent=j+1;
            for(size_t j=0;j<sizeof buffer.before;j++)if(reinterpret_cast<const unsigned char*>(buffer.before)[j]!=0xa5)guard++;
            for(size_t j=0;j<sizeof buffer.after;j++)if(reinterpret_cast<const unsigned char*>(buffer.after)[j]!=0xa5)guard++;
            skynet_storage_info v={};
            int valid=!rc&&!guard&&!skynet_storage_decode(raw,sizeof buffer.raw,extent,&v);
            installLog("SKYNET V006A path=%s fstatfs rc=%d errno=%d extent=%u guard=%u valid=%d total=%llu available=%llu",p.c_str(),rc,e,(unsigned)extent,(unsigned)guard,valid,(unsigned long long)v.total,(unsigned long long)v.available);
            if(valid&&extent==472){
                char fs[17]={},mounted[89]={};memcpy(fs,raw+280,16);memcpy(mounted,raw+384,88);
                uint32_t fsid[2];memcpy(fsid,raw+192,8);
                for(char &c:fs)if(c&&((unsigned char)c<32||(unsigned char)c>126))c='?';
                for(char &c:mounted)if(c&&((unsigned char)c<32||(unsigned char)c>126))c='?';
                installLog("SKYNET V006A path=%s fstype=%s fsid=%08x:%08x mounted=%s",p.c_str(),fs,(unsigned)fsid[0],(unsigned)fsid[1],mounted);
            }
            if(guard){close(fd);installLog("SKYNET V006A unsafe guard; stop inventory");return;}
        }
        close(fd);
    }
    installLog("SKYNET V006A USB inventory END");
}
