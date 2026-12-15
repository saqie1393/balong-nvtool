// 
//  Descriptors of the internal structure of nvram files
// 

// Huawei data types
#define U32 uint32_t 
#define U16 uint16_t
#define U8 uint8_t

#define FILE_MAGIC_NUM 0x224e4944 // File header signature

//  NVRAM file structure
// 
//------- control structure -----------------
// +00 Header (nvfile_header) - 96 bytes
// +file_offset - file directory
// +item_offset - cell directory
// 4-byte CRC of the control structure
//-------- cell data ----------------------
// data is stored sequentially, cell after cell, with no gaps
//


// nv-file header structure
struct nvfile_header {

    U32 magicnum;   // signature
    U32 ctrl_size;  // size of the control structures (offset to the data)
    U16 version;    // * file version * /
    U8 modem_num;   // modem number for multi-modem configurations
    U8 crcflag;     // CRC-present flag
    U32 file_offset; // offset to the file list
    U32 file_num;    // number of files in the list 
    U32 file_size;   // size of the file list
    U32 item_offset;  // offset to the cell list
    U32 item_count;   // number of cells in the list
    U32 item_size;    // size of the cell list
    U8 reserve2 [12];
    U32 timetag [4]; // timestamp
    U8 product_version [32]; // device version
};

//  File directory entry
struct nv_file {
    U32 id; // file number
    U8 name [28]; // file name
    U32 size; // file size
    U32 offset; // offset to the file
};

// Cell directory entry
struct nv_item {
    U16 id; // cell number
    U16 len; // size in bytes
    U32 off; // offset from the start of the file
    U16 file_id; // file this cell belongs to
    U16 priority; // cell priority
    U8 modem_num; // modem number
    U8 reserved [3]; 
};
