/* 8 functions from 0x020EE098 to 0x020EEEA4 (main), found by ds-decomp. */
#include "common.h"

extern u8 *data_02160aec;
extern u32 data_02155c3c;
extern char data_02151cd0[];
extern u8 *data_02160204;
extern void func_020eec70(void);
extern void *func_0210c594(u32, u32);
extern void func_021091b4(void);
extern void func_0210ca6c(u32, u32);
extern void *func_021092d8(char *);
extern s32 func_02092ab0(void *, s32);
extern s32 func_02092994(void *, s32);
extern void func_021093b0(void *);
extern void func_020e95ec(void *);
extern void func_020e965c(u8 *, u8 *);
extern char *func_0210eb98(const char *, ...);
extern void *func_02109b14(const char *, s32);
extern char data_02151ce0[], data_02151cf4[];
extern void func_021167ac(void *, s32);
extern void func_020eedc8(void);
extern void func_020eedcc(void);
extern void func_02009150(void *, void *);
extern u8 data_02151c8c[20];
extern void func_0210eb80(u8 *);
extern void linked_list_remove(u8 *, u8 *);
extern void func_0210c5dc(u8 *);
extern void func_020e9620(u8 *);
extern void func_020eed30(s32);
extern void func_020f1e2c(void);
extern void func_0210dae0(u8 *);
extern void func_0210db10(u8 *);
extern void func_020eeea4(void);
extern char data_02151ca0[];
extern char data_02151ca4[];
extern char data_02151cb8[];
extern char data_02151ccc[];
extern s32 func_0210cc54(const char *);
extern s32 func_0210cd90(s32);
extern void *func_0210c518(u32, void *);
extern void func_02008e68(s32, void *, s32);
extern void func_02005e80(char *, const char *, ...);
extern s32 func_0210e7f0(char *, void *);
extern s32 func_0210e848(char *, void *);
extern void func_021167f0(void *, void *);

u8 *func_020ee52c(s32 arg0);
#pragma push
#pragma optimization_level 3
#pragma opt_loop_invariants off

#pragma pop

extern void func_0210c094(void *, void *, void *, void *);

extern s32 func_020ee098(void);
#pragma push
#pragma opt_lifetimes on
void func_020ee6c8(u32 mapId) {
    /* Load the map dimensions and expand its compressed text cells into terrain records. */
    char sizeCsvPath[0x30];
    MapCompressionHeader header;
    u8 *decodedMap, *compressedMap;
    u8 *encodedCell, *terrainCell;
    void *sizeCsv = 0;
    s32 zero = 0;
    s16 width;
    s32 y, x, paddingIndex, paddingColumn;
    s32 height;
    func_020eec70();
    data_02160aec=func_0210c594(0x58d3c,data_02155c3c);
    func_021091b4();
    func_020ee574();
    *(s16 *)(data_02160aec+FIELD_TERRAIN_ROW_STRIDE)=zero;
    *(s16 *)(data_02160aec+FIELD_TERRAIN_ROW_COUNT)=zero;
    *(u16 *)(data_02160aec+12)=mapId;
    if(mapId) {
        func_021167ac(data_02160aec,zero);
        func_0210ca6c((u32)data_02151cd0,(u32)func_020ee098);
        func_02005e80(sizeCsvPath,data_02151ce0);
        sizeCsv=func_021092d8(sizeCsvPath);
        if(func_02092ab0(sizeCsv,(u16)mapId)!=0x400) {
            *(s16 *)(data_02160aec+FIELD_TERRAIN_ROW_STRIDE)=func_02092994(sizeCsv,zero);
            width=*(s16 *)(data_02160aec+FIELD_TERRAIN_ROW_STRIDE);
            *(s16 *)(data_02160aec+FIELD_TERRAIN_ROW_COUNT)=func_02092994(sizeCsv,zero);
            height=*(s16 *)(data_02160aec+FIELD_TERRAIN_ROW_COUNT);
        }
        if(data_02160204[0x139]==1) {
            width=*(s16 *)(data_02160aec+FIELD_TERRAIN_ROW_STRIDE);
            height=*(s16 *)(data_02160aec+FIELD_TERRAIN_ROW_COUNT);
            *(s16 *)(data_02160aec+FIELD_TERRAIN_ROW_STRIDE)=128;
            *(s16 *)(data_02160aec+FIELD_TERRAIN_ROW_COUNT)=128;
            if(width>128 || height>128) {
                *(s16 *)(data_02160aec+FIELD_TERRAIN_ROW_STRIDE)=width;
                *(s16 *)(data_02160aec+FIELD_TERRAIN_ROW_COUNT)=height;
            }
        }
        if(sizeCsv) func_021093b0(sizeCsv);
        func_020e95ec(data_02160aec+0x58bf4);
        func_020e965c(data_02160aec+0x58bf4,data_02160aec+0x58c20);
        *(u32 *)(data_02160aec+0x58c2c)=0x1f00c0;
        compressedMap=func_02109b14(func_0210eb98(data_02151cf4,mapId),zero);
        func_021091b4();
        header.size=*(u32 *)compressedMap>>8;
        decodedMap=func_0210c594(header.size,data_02155c3c);
        func_021091b4();
        func_02009150(compressedMap,decodedMap);
        func_021091b4();
        if(decodedMap) {
            encodedCell=decodedMap;
            terrainCell=data_02160aec+FIELD_TERRAIN_CELLS;
            for(y=zero;y<height;y++) {
                for(x=zero;x<width;x++) {
                    if(y<*(s16 *)(data_02160aec+FIELD_TERRAIN_ROW_COUNT) && x<*(s16 *)(data_02160aec+FIELD_TERRAIN_ROW_STRIDE)) {
                        if(encodedCell[0]!=32) terrainCell[0]=encodedCell[0]-64; else terrainCell[0]=255;
                        if(encodedCell[1]!=32) terrainCell[2]=encodedCell[1]-65; else terrainCell[2]=0;
                        terrainCell[3]=0; terrainCell[4]=0;
                        if(encodedCell[2]!=32) {terrainCell[3]=encodedCell[2]-32;terrainCell[4]=encodedCell[2]-32;}
                        if(encodedCell[3]!=32) terrainCell[1]=encodedCell[3]-64; else terrainCell[1]=255;
                        if(encodedCell[4]!=32) terrainCell[5]=encodedCell[4]-32; else terrainCell[5]=255;
                        if(encodedCell[5]>=97 && encodedCell[5]<=122) {terrainCell[6]=encodedCell[5]-96;terrainCell[7]=99;}
                        else if(encodedCell[5]>=65 && encodedCell[5]<=90) {terrainCell[6]=0;terrainCell[7]=encodedCell[5]-64;}
                        else {terrainCell[6]=0;terrainCell[7]=99;}
                        encodedCell+=6;
                    } else {terrainCell[0]=255;terrainCell[1]=255;terrainCell[3]=0;}
                    terrainCell+=FIELD_TERRAIN_CELL_SIZE;
                }
                if(data_02160204[0x139]==1 && width<*(s16 *)(data_02160aec+FIELD_TERRAIN_ROW_STRIDE)) {
                    for(paddingIndex=zero;paddingIndex<*(s16 *)(data_02160aec+FIELD_TERRAIN_ROW_STRIDE)-width;paddingIndex++) {
                        terrainCell[0]=255;terrainCell[1]=255;terrainCell[3]=0;terrainCell+=FIELD_TERRAIN_CELL_SIZE;
                    }
                }
                encodedCell+=2;
            }
            if(data_02160204[0x139]==1 && height<*(s16 *)(data_02160aec+FIELD_TERRAIN_ROW_COUNT)) {
                for(paddingIndex=zero;paddingIndex<*(s16 *)(data_02160aec+FIELD_TERRAIN_ROW_COUNT)-height;paddingIndex++) {
                    for(paddingColumn=zero;paddingColumn<*(s16 *)(data_02160aec+FIELD_TERRAIN_ROW_STRIDE);paddingColumn++) {
                        terrainCell[0]=255;terrainCell[1]=255;terrainCell[3]=0;terrainCell+=FIELD_TERRAIN_CELL_SIZE;
                    }
                }
            }
            if(decodedMap) func_0210c5dc(decodedMap);
            func_021091b4();
        }
        if(compressedMap) func_0210c5dc(compressedMap);
        func_021091b4();
        ((void (*)(s32,s32,s32,s32))func_020eedc8)(0,0,*(s16 *)(data_02160aec+FIELD_TERRAIN_ROW_STRIDE)-1,*(s16 *)(data_02160aec+FIELD_TERRAIN_ROW_COUNT)-1);
        func_021091b4();
        func_020eedcc();
        func_021091b4();
        *(s16 *)(data_02160aec+0x58bd8)=0x7fff;
    } else {
        terrainCell=data_02160aec+FIELD_TERRAIN_CELLS;
        for(x=zero;x<FIELD_TERRAIN_CELL_CAPACITY;x++) {terrainCell[0]=255;terrainCell[1]=255;terrainCell[3]=0;terrainCell+=FIELD_TERRAIN_CELL_SIZE;}
    }
}
#pragma pop
