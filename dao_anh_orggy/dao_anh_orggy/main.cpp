#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct BmpParameter
{
    unsigned short id_field;
    unsigned int Size_BMP;
    unsigned int application_specific;
    unsigned int pixel_array_offset;
    unsigned int DIB_header_size;
    unsigned int width;
    unsigned int height;
    unsigned short color_planes;
    unsigned short per_pixel;
    unsigned int bi_rgb;
    unsigned int size_bitmap_data;
    unsigned int metre_horizontal;
    unsigned int metre_vertical;
    unsigned int color_the_palette;
    unsigned  int color_important;

} BmpParameter;

int main()
{
    FILE* fptr;
    FILE* WRITE;

    unsigned char buff[150]; // dib header
    fptr = fopen("1.bmp", "rb");
    if (fptr == NULL)
    {
        printf("khong tim thay file\n");
        return 1;
    }
    else
    {
        printf("tim thay file\n");
        fread(buff, 0x36, 1, fptr);
    }

    BmpParameter luan;

    memcpy(&luan.id_field, buff, 2);
    memcpy(&luan.Size_BMP, buff + 2, 4);
    memcpy(&luan.application_specific, buff + 6, 4);
    memcpy(&luan.pixel_array_offset, buff + 10, 4);
    memcpy(&luan.DIB_header_size, buff + 14, 4);
    memcpy(&luan.width, buff + 18, 4);
    memcpy(&luan.height, buff + 22, 4);
    memcpy(&luan.color_planes, buff + 26, 2);
    memcpy(&luan.per_pixel, buff + 28, 2);
    memcpy(&luan.bi_rgb, buff + 30, 4);
    memcpy(&luan.size_bitmap_data, buff + 34, 4);
    memcpy(&luan.metre_horizontal, buff + 38, 4);
    memcpy(&luan.metre_vertical, buff + 42, 4);
    memcpy(&luan.color_the_palette, buff + 46, 4);
    memcpy(&luan.color_important, buff + 50, 4);

    unsigned char* buff_1 = (unsigned char*)malloc(luan.Size_BMP);

    memcpy(buff_1, buff, luan.pixel_array_offset);
    fread(buff_1 + luan.pixel_array_offset, luan.Size_BMP - luan.pixel_array_offset, 1, fptr);
    fclose(fptr);

    unsigned int bytes_per_pixel = luan.per_pixel / 8;         // 3 byte/pixel
    unsigned int total_byte_in_line = luan.width * bytes_per_pixel;     // 2700 byte
    unsigned int middle_pix_in_line = luan.width / 2;
    unsigned int padding = (4-(total_byte_in_line % 4))%4; // %4 ở cuối là để tránh lúc nếu số byte lúc đầu đủ chia hết cho 4 thì khi dùng công thức kia sẽ thành ra dư 4 byte
    unsigned int padded_byte_in_line= total_byte_in_line + padding;
    unsigned char** bang_mau = (unsigned char**)malloc(luan.height * sizeof(unsigned char*));

    //    tmp[3];
    //    for (int j = 0; j < 450; j++) {
    //        memcpy(tmp, bang_mau[0] + j * 3, 3);
    //        memcpy(bang_mau[0] + j * 3, bang_mau[0] + 2700 - (3 + 3 * j)
    //            , 3
    //    }
    //    memcpy(bang_mau[0] + 2700 - (3 + 3 * j), tmp,
    //        , 3
    //}
    unsigned char* tmp = (unsigned char*)malloc(bytes_per_pixel);;
    for (unsigned int i = 0; i < luan.height; i++)
    {
        bang_mau[i] = (unsigned char*)malloc(padded_byte_in_line);
        memcpy(bang_mau[i], buff_1 + (luan.pixel_array_offset + i * padded_byte_in_line), padded_byte_in_line);
        for (unsigned int j = 0; j < (padded_byte_in_line / (2 * bytes_per_pixel)); j++) {
            memcpy(tmp, bang_mau[i] + j * bytes_per_pixel, bytes_per_pixel);
            memcpy(bang_mau[i] + j * bytes_per_pixel, bang_mau[i] + padded_byte_in_line - (bytes_per_pixel * (1 + j)), bytes_per_pixel);
            memcpy(bang_mau[i] + padded_byte_in_line - (bytes_per_pixel * (1 + j)), tmp, bytes_per_pixel);
        }

    }
   


    WRITE = fopen("1_xuat.bmp", "wb");
    fwrite(&luan.id_field, sizeof(luan.id_field), 1, WRITE);
    fwrite(&luan.Size_BMP, sizeof(luan.Size_BMP), 1, WRITE);
    fwrite(&luan.application_specific, sizeof(luan.application_specific), 1, WRITE);
    fwrite(&luan.pixel_array_offset, sizeof(luan.pixel_array_offset), 1, WRITE);
    fwrite(&luan.DIB_header_size, sizeof(luan.DIB_header_size), 1, WRITE);
    fwrite(&luan.width, sizeof(luan.width), 1, WRITE);
    fwrite(&luan.height, sizeof(luan.height), 1, WRITE);
    fwrite(&luan.color_planes, sizeof(luan.color_planes), 1, WRITE);
    fwrite(&luan.per_pixel, sizeof(luan.per_pixel), 1, WRITE);
    fwrite(&luan.bi_rgb, sizeof(luan.bi_rgb), 1, WRITE);
    fwrite(&luan.size_bitmap_data, sizeof(luan.size_bitmap_data), 1, WRITE);
    fwrite(&luan.metre_horizontal, sizeof(luan.metre_horizontal), 1, WRITE);
    fwrite(&luan.metre_vertical, sizeof(luan.metre_vertical), 1, WRITE);
    fwrite(&luan.color_the_palette, sizeof(luan.color_the_palette), 1, WRITE);
    fwrite(&luan.color_important, sizeof(luan.color_important), 1, WRITE);
    for (unsigned int i = 0; i < luan.height; i++)
    {
        fwrite(bang_mau[i], padded_byte_in_line, 1, WRITE);
        free(bang_mau[i]);
    }

    free(bang_mau);
    free(buff_1);
    fclose(WRITE);

    return 0;
}
