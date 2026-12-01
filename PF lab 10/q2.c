#include<stdio.h>
int main(){
    FILE* input = fopen("attendance.txt", "wb");
    if(input == NULL){
        printf("Error");
        return 1;
    }else {
        fprintf(input ,"%-3d %-15s %3d\n", 1 , "Ayesha" , 18);
        fprintf(input ,"%-3d %-15s %3d\n", 2 , "Bilal" , 14);
        fprintf(input ,"%-3d %-15s %3d\n", 3 , "Hamza" , 20);
        fprintf(input ,"%-3d %-15s %3d\n", 4 , "Sana" , 12);
        fprintf(input ,"%-3d %-15s %3d\n", 5 , "Zainab" , 16);
    }

    fclose(input);

    FILE* attendane = fopen("attendance.txt","rb+");
    if(attendane == NULL){
        printf("Error");
        return 1;
    }else{
        int roll_no =-1;
        char name[20];
        int lec_att;
        int leaves;
        float att_per=0;
            printf("enter roll no\n");
            scanf(" %d", &roll_no);

            printf("enter leaves (0 if non)\n");
            scanf(" %d", &leaves);
            fseek(attendane,(roll_no-1)*24,SEEK_SET);
            fscanf(attendane,"%d %s %d", &roll_no,name,&lec_att);

            if(leaves == 0){
                att_per = (lec_att/20.0)*100.0;
                if(att_per <75.00){
                    printf("%s: %d/20 (%.2f) Short attendance\n",name,lec_att,att_per);
                }else{
                    printf("%s: %d/20 (%.2f)\n",name,lec_att,att_per);
                }
            }else{
                
                printf("Roll number for leave: %-3d lectures: %d\n",roll_no,leaves);

                fseek(attendane,(roll_no-1)*24,SEEK_SET);
                fscanf(attendane,"%d %s %d", &roll_no,name,&lec_att);
                if(lec_att < 20){
                    fseek(attendane,(roll_no-1)*24,SEEK_SET);
                    fprintf(attendane,"%-3d %-15s %3d\n",roll_no,name,lec_att+leaves);

                    att_per = ((lec_att+leaves)/20.0)*100.0;
                    if((lec_att+leaves) <75.00){
                        printf("%s: now %d/20 (%.2f) Short attendance\n",name, (lec_att+leaves) ,att_per);
                    }else{
                        printf("%s: now %d/20 (%.2f)\n",name, (lec_att+leaves) ,att_per);
                    }
                }else{
                    
                    printf("attendance already 100\n");
                    printf("%s: %d/20 (100)\n",name,lec_att,att_per);
                }
            }
            fseek(attendane, -24, SEEK_END);
            fscanf(attendane, "%d %s %d", &roll_no, name, &lec_att);
            printf("Last record: %d %s %d\n", roll_no, name, lec_att);

    }
    fclose(attendane);
}