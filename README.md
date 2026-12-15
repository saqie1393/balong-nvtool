# balong-nvtool

## Russian

A utility for processing NVRAM images of devices based on the Hisilicon Balong chipset.

This utility can perform various operations on NVRAM images. As an image you can use either a file holding the working copy of the NVRAM (nv.bin) or NVRAM partition images (nvdload, nvdefault, nvbacklte). The nvimg partition image is not suitable for this purpose — it is a filesystem partition, from which the nv.bin file must first be extracted. Inside the device the working copy of the nvram is usually located at `/mnvm2:0/nv.bin`.

The utility can show the image map and extract individual or all cells and component files from it. Any cell can be edited in place (in hex or text form), or a cell image can be loaded from an external file. The program has a built-in database of the vendor names of all known cells.  
The program can also brute-force the v4 OEM and SIMLOCK codes matching the given nvram image.

The `modem-bin` directory holds builds of the utility meant to run inside the modem (under the Linux running on the modem). This version of the utility can directly edit the working copy of the nvram (nv.bin) with correct checksum recalculation.

## English

Hisilicon Balong NVRAM image editing utility.

This utility can read and edit NVRAM images. Both NVRAM file (nv.bin) and NVRAM parititions (nvdload, nvdefault, nvbacklte) are supported. "nvimg" is a file partition with jffs/yaffs file system and is not suitale for editing directly. You should extract "nv.bin" from it first. This file is usually available inside the device as `/mnvm2:0/nv.bin`.

One can get NVRAM image contents, extract all or selected NVRAM items and component files. It's also possible to edit any NVRAM item or load it from external file. The program contains names for all known NVRAM items.  
There's also v4 OEM and SIMLOCK code brute force functionality.

`modem-bin` directory contains binary files for the on-device Linux. It can edit `/mnvm2:0/nv.bin` file directly and correctly recalculate all checksums.

This software is in Russian only. Use machine translation if needed.  
Please ask questions only about the program itself. No questions about devices, boot pins, loaders, NVRAM backups allowed.