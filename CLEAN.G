echo 'Delete raster ASM objects'
cd raster
Rm *.o
cd ..
echo 'Delete bitmap ASM objects'
cd bitmaps
Rm *.o
cd ..
echo 'Delete sound ASM objects'
cd sound
Rm *.o
cd ..
echo 'Delete system ASM objects'
cd system
Rm *.o
echo 'Delete system ISR ASM objects'
cd isr
Rm *.o
cd ..
cd ..
echo 'Delete C object files'
cd build
Rm *.o
cd ..
echo 'Delete program'
Rm *.tos
Rm *.pro
echo 'Delete image'
Rm *.img