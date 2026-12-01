#include<stdio.h>
int main(){
    float amount;
    char category[20];
    FILE* input = fopen("expense.txt","wb");

    fprintf(input,"%-12s %9.2f\n", "Food",1200.00);
    fprintf(input,"%-12s %9.2f\n", "Transport",500.00);
    fprintf(input,"%-12s %9.2f\n", "Books",850.00);
    fprintf(input,"%-12s %9.2f\n", "Mobile",300.00);

    fclose(input);

    FILE* expense = fopen("expense.txt","ab");
    

    printf("Enter category: \n");
    scanf(" %s", &category);

    printf("Enter amount: \n");
    scanf("%f", &amount);
    fseek(expense, 0, SEEK_END);
    fprintf(expense,"%-12s %9.2f\n", category,amount);
    fclose(expense);

    FILE* last_two = fopen("expense.txt","rb+");
    
    fseek(last_two, -2*23 , SEEK_END);
    fscanf(last_two,"%s %f", category, &amount);
    printf("Latest two: %s %f , ",category,amount);

    fscanf(last_two,"%s %f", category, &amount);
    printf("%s %f , \n",category,amount);
    int Entry;
    float corr_am;
    printf("enter city number ( 1 = Food , 2 = Transport , 3 = Books , 4 = Mobile , 5= you added)\n");
    printf("Entry to fix:");
    scanf(" %d", &Entry);
    printf("Correct amount : ");
    scanf(" %f", &corr_am);
    printf("\n");

    for(int i = 0 ; i < 5; i++){
        fseek(last_two, (i*23), SEEK_SET);
        fscanf(last_two,"%s %f", category, &amount);
        printf("%s %f\n",category,amount);
    }
}