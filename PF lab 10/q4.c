#include<stdio.h>
#include<stdlib.h>
#include<string.h>
int main(){

    FILE* input = fopen("hotel.txt","wb");
    fprintf(input,"%3d %c %-20s %2d %8.2f\n", 101,'F',"-",0,8000.0);
    fprintf(input,"%3d %c %-20s %2d %8.2f\n", 102,'F',"-",0,8000.0);
    fprintf(input,"%3d %c %-20s %2d %8.2f\n", 103,'F',"-",0,8000.0);
    fprintf(input,"%3d %c %-20s %2d %8.2f\n", 104,'F',"-",0,8000.0);
    fprintf(input,"%3d %c %-20s %2d %8.2f\n", 105,'F',"-",0,8000.0);
    fprintf(input,"%3d %c %-20s %2d %8.2f\n", 106,'F',"-",0,8000.0);
    fprintf(input,"%3d %c %-20s %2d %8.2f\n", 107,'F',"-",0,8000.0);
    fprintf(input,"%3d %c %-20s %2d %8.2f\n", 108,'F',"-",0,8000.0);
    fprintf(input,"%3d %c %-20s %2d %8.2f\n", 109,'F',"-",0,8000.0);
    fprintf(input,"%3d %c %-20s %2d %8.2f\n", 110,'F',"-",0,8000.0);

    fclose(input);

    FILE* hotel= fopen("hotel.txt","rb+");
    char status;
    float price;
    char name[20];
    int nights;

    char guest[20];
    int room_no;
    int Book_nights;

    printf("enter your room number:\n");
    scanf(" %d", &room_no);

    printf("enter your name:\n");
    scanf(" %s", guest);

    printf("enter the number of nights\n");
    scanf(" %d", &Book_nights);

    fseek(hotel,(room_no - 101)*39,SEEK_SET);
    fscanf(hotel,"%d %c %s %d %f", &room_no, &status, name,&nights,&price);

    if(status == 'B'){
        printf("Already booked");
    }else if (status == 'F') {
        status = 'B';
        fseek(hotel,(room_no - 101)*39,SEEK_SET);
        fprintf(hotel,"%3d %c %-20s %2d %8.2f\n", room_no,status,guest,Book_nights,price);
        printf("your room booked!!\n");
    }
    rewind(hotel);
    char guests[10][21];
    int rooms[10];

    for(int i = 0;i<10;i++){
        fseek(hotel,(i)*39,SEEK_SET);
        fscanf(hotel,"%d %c %s %d %f", &room_no, &status, name,&nights,&price);

        strcpy(guests[i],name);
        rooms[i] = room_no;
    }
    printf("enter a guest name:\n");
    scanf(" %s",guest);
    for(int i = 0;i<10;i++){

        if(strcmp(guests[i],guest) == 0){
            fseek(hotel,(i)*39,SEEK_SET);
            fscanf(hotel,"%d %c %s %d %f", &room_no, &status, name,&nights,&price);
            printf("%s is in room %d\n", name , room_no);
            break;
        }
    }
    printf("Enter room number to checkout:\n");
    scanf(" %d", &room_no);

    fseek(hotel,(room_no-101)*39,SEEK_SET);
    fscanf(hotel,"%d %c %s %d %f", &room_no, &status, name,&Book_nights,&price);

    float bill = price*Book_nights;
    printf("Check-out room: %d\n",room_no);
    printf("Bill: %d x %f = %f",Book_nights,price,bill);

    fseek(hotel, (room_no - 101) * 39, SEEK_SET);
    fprintf(hotel,"%3d %c %-20s %2d %8.2f\n",room_no,'F',"-",0,8000.0);

    fclose(hotel);
}
