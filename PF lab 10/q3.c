#include<stdio.h>
#include<stdlib.h>
int main(){

    FILE*input = fopen("temperature.txt","wb");
    // entering records using loop
    char city_name[20];
    float temp;
    for(int i =0 ; i < 5; i++){
        printf("enter city name\n");
        scanf(" %s", city_name);
        printf("enter temperature\n");
        scanf(" %f", &temp);
        fprintf(input,"%-10s %5.1f\n", city_name, temp);
    }

    fclose(input);

    FILE* temperature = fopen("temperature.txt","rb+");

    int city_no;
    int corr;
    printf("enter city number ( 1 = Karachi , 2 = Lahore , 3 = islamabad , 4 = quetta , 5 = peshawar)\n");
    scanf(" %d",&city_no);
    fseek(temperature, (city_no - 1)*17, SEEK_SET);
    fscanf(temperature, "%s %f", city_name , &temp );
    printf("%s %5.1f\n",city_name,temp);

    printf("City no to correct: ");
    scanf("%d", &corr);
    printf("New temperature:");
    scanf("%f", &temp);

    fseek(temperature, (corr - 1)*17, SEEK_SET);
    fscanf(temperature, "%s %f", city_name , &temp );

    printf("%s updated to %f\n", city_name,temp);
    fseek(temperature, (corr - 1)*17, SEEK_SET);
    fprintf(temperature,"%-10s %5.1f\n",city_name,temp);

    rewind(temperature);
    float highest = 0;
    char hottest_c[20];
    for(int i = 1;i<=5;i++){
        fseek(temperature, (i - 1)*17, SEEK_SET);
        fscanf(temperature, "%s %f", city_name , &temp );
        if(temp > highest){
            highest = temp;
            strcpy(hottest_c,city_name);
        } 
    }
    printf("Hottest City: %s (%f)\n",hottest_c,highest);

    fclose(temperature);
}