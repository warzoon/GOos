#include "fat12.h"
typedef struct {
    unsigned char jmp[3]; char oem[8]; unsigned short bytes_per_sector;
    unsigned char sectors_per_cluster; unsigned short reserved_sectors;
    unsigned char num_fats; unsigned short root_entries; unsigned short total_sectors;
    unsigned char media; unsigned short sectors_per_fat;
    // ... (other fields not needed)
} __attribute__((packed)) BPB;

typedef struct {
    char name[11]; unsigned char attr; unsigned char reserved;
    unsigned short creation_time, creation_date, last_access;
    unsigned short first_cluster_high, write_time, write_date;
    unsigned short first_cluster_low; unsigned int size;
} __attribute__((packed)) DirEntry;

static BPB* bpb;
static unsigned char* fat;
static DirEntry* root_dir;
static unsigned char* data_area;
static unsigned int cluster_size;

void init_fat12(void* image) {
    bpb = (BPB*)image;
    fat = (unsigned char*)image + bpb->reserved_sectors * 512;
    root_dir = (DirEntry*)(fat + bpb->num_fats * bpb->sectors_per_fat * 512);
    data_area = (unsigned char*)root_dir + bpb->root_entries * 32;
    cluster_size = bpb->sectors_per_cluster * 512;
}

static void to_shortname(const char* name, char sn[11]) {
    for (int i=0;i<11;i++) sn[i]=' ';
    int idx=0;
    while (*name && *name!='.' && idx<8) sn[idx++] = *name++;
    if (*name=='.') name++;
    idx=8;
    while (*name && idx<11) sn[idx++] = *name++;
}

int fat12_open(const char* name) {
    char sn[11]; to_shortname(name, sn);
    for (int i=0; i<bpb->root_entries; i++) {
        if (root_dir[i].name[0]==0x00) break;
        if (root_dir[i].attr & 0x08 || root_dir[i].name[0]==0xE5) continue;
        int match=1;
        for (int j=0;j<11;j++) { if (root_dir[i].name[j]!=sn[j]) {match=0;break;} }
        if (match) return i+1;
    }
    return -1;
}

int fat12_read(int fd, void* buf, unsigned int size) {
    if (fd<1) return -1;
    DirEntry* ent = &root_dir[fd-1];
    unsigned int cluster = ent->first_cluster_low;
    unsigned int bytes=0;
    unsigned char* out = (unsigned char*)buf;
    while (bytes < size && cluster >=2) {
        unsigned char* sector = data_area + (cluster-2)*cluster_size;
        for (unsigned int i=0; i<cluster_size && bytes<size; i++)
            out[bytes++] = sector[i];
        unsigned int fat_offset = cluster*3/2;
        unsigned int fat_entry = *((unsigned short*)(fat+fat_offset));
        if (cluster%2==0) cluster = fat_entry & 0xFFF;
        else cluster = fat_entry>>4;
        if (cluster >= 0xFF8) break;
    }
    return bytes;
}

void fat12_close(int fd) {}

int fat12_delete(const char* name) {
    char sn[11]; to_shortname(name, sn);
    for (int i=0; i<bpb->root_entries; i++) {
        if (root_dir[i].name[0]==0x00) break;
        if (root_dir[i].attr & 0x08 || root_dir[i].name[0]==0xE5) continue;
        int match=1;
        for (int j=0;j<11;j++) if (root_dir[i].name[j]!=sn[j]) {match=0;break;}
        if (match) { root_dir[i].name[0]=0xE5; return 0; }
    }
    return -1;
}

int fat12_list(char* buf, unsigned int max) {
    int pos=0;
    for (int i=0; i<bpb->root_entries; i++) {
        if (root_dir[i].name[0]==0x00) break;
        if (root_dir[i].name[0]==0xE5) continue;
        if (root_dir[i].attr & 0x08) continue;
        char name[13]; int n=0;
        for (int j=0;j<8 && root_dir[i].name[j]!=' ';j++) name[n++]=root_dir[i].name[j];
        if (root_dir[i].name[8]!=' ') { name[n++]='.';
            for (int j=8;j<11 && root_dir[i].name[j]!=' ';j++) name[n++]=root_dir[i].name[j];
        }
        name[n]='\0';
        if (pos+n+1 > max) break;
        for (int k=0;k<n;k++) buf[pos++]=name[k];
        buf[pos++]='\n';
    }
    buf[pos]='\0';
    return pos;
}