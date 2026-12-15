// 
//   Utility to assemble the nvdload firmware partition from the nvimg and xml components
//  
//
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#ifdef WIN32
#include <windows.h>
#include "printf.h"
#endif

int main(int argc, char* argv[]) {

FILE* in;  
FILE* out;

uint32_t cs=0;

char* bufimg; // buffer for NVIMG
char* bufxml; // buffer for XML

struct {
  uint32_t sig1;
  uint32_t start1;
  uint32_t len1;
  uint32_t sig2;
  uint32_t start2;
  uint32_t len2;
  uint8_t zero[60];
} hdr;  


if (argc != 3) {
  printf("\n! No input file names specified for combining\n\
Command-line format:\n\n\
  %s nvimg-file xml-file\n\n\
Output file - nvdload.nvd\n\n",argv[0]);
  exit(0);
}

// fill in the header
#ifndef WIN32
bzero(&hdr,sizeof(hdr));
#else
memset(&hdr, 0, sizeof(hdr));
#endif
hdr.sig1 = 0x766e;
hdr.sig2 = 0x766e;


// read the NVIMG partition
in=fopen(argv[1],"rb");
if (in == 0) {
  printf("\n Error opening NVIMG file %s\n",argv[1]);
  exit(0);
}

fseek(in,0,SEEK_END);
hdr.len1=ftell(in);
rewind(in);
bufimg=malloc(hdr.len1);
fread(bufimg,1,hdr.len1,in);
fclose(in);

// read the XML partition
in=fopen(argv[2],"rb");
if (in == 0) {
  printf("\n Error opening XML file %s\n",argv[1]);
  exit(0);
}

fseek(in,0,SEEK_END);
hdr.len2=ftell(in);
rewind(in);
bufxml=malloc(hdr.len2);
fread(bufxml,1,hdr.len2,in);
fclose(in);

// compute the component positions
hdr.start1=0x54;
hdr.start2=hdr.start1+hdr.len1;

// write the components
out=fopen("nvdload.nvd","wb");
fwrite(&hdr,1,0x54,out);

printf("\n Type    start    size \n--------------------------");

printf("\nNVIMG  %08x  %08x",hdr.start1,hdr.len1);
fwrite(bufimg,1,hdr.len1,out);

printf("\nXML    %08x  %08x",hdr.start2,hdr.len2);
fwrite(bufxml,1,hdr.len2,out);

// file tail
fwrite(&cs,1,4,out);

printf("\n");  

}

