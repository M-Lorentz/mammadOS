#include <stdint.h>
#include <stdio.h>
#include <bootparams.h>

void __attribute__((sysv_abi)) kmain() {
    BootParams* bp = (BootParams*) 0x50000;
    printf("\n!!!!!! Hello from MAMMAD OS 64 bit !!!!!!\n");
    printf("Hard Disk Name: %s\n", bp->dev.name);

    // Entry* entry = 
    // if(check_long_mode())
        // printf("-> long mode is supported!\n");
    // else {
    //     printf("-> long mode is NOT supported!\n");
    //     panic();
    // }
    // find_ahci_controllers();
    while(1);
}
