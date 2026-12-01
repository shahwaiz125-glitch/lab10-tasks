#include<stdio.h>
int main(){
    char item_name[50];
    float price; 

    FILE *item = fopen("items.txt","wb");
    if(item == NULL){
        printf("error");
        return 1;
    }else{
        fprintf(item, "%4d %20s %.2f %5d",1,"rice",250.00,40);
        fprintf(item, "%4d %20s %.2f %5d",2,"Sugar",160.00,25);
        fprintf(item, "%4d %20s %.2f %5d",3,"Milk",220.00,30);
        fprintf(item, "%4d %20s %.2f %5d",4,"CookingOil",560.00,12);
        fprintf(item, "%4d %20s %.2f %5d",5,"Tea",450.00,18);
    }
    fclose(item);

    FILE *item2 = fopen("items.txt", "rb+");
    if(item2 == NULL){
        printf("Error\n");
        return 1;
    }else {
        int item_no =-1;
        int quantity;
        int stock;
        float bill=0;
        float total=0;
        while(item_no !=0){
            printf("enter number of items (0 to exit)\n");
            printf("1 = rice , 2 = sugar , 3 = milk , 4 = cookingoil , 5= tea\n");
            scanf(" %d", &item_no);

            if(item_no == 0){
                printf("Item No : 0\n");
                break;
            }else{
                printf("Enter quantity\n");
                scanf(" %d", &quantity);
            }
            fseek(item2, (item_no - 1)*41, SEEK_SET);
            fscanf(item2, "%d %s %f %d", &item_no, item_name , &price, &stock);
            if(stock >= quantity){
                total = quantity * price;
                bill += total;
                printf("Item No : %-3d Quantity : %d\n",item_no,quantity);
                printf("%-9s %d x %.2f = %.2f\n",item_name,quantity,price,total);

                //updating stocks
                fseek(item2, (item_no - 1)*41, SEEK_SET);
                fprintf(item2, "%4d %20s %9.2f %5d",item_no,"item_name",price,stock - quantity);
            }else{
                printf("Not in stock!!\n");
            }
        }
        printf("Total bill: %.2f", bill);
    }
    fclose(item2);
}