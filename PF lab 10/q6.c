#include<stdio.h>
int ids[6]= {101, 102, 103, 104, 105, 106};

void grow(int heights[],int n){
    if(n == 0){
        return;
    }else{
        grow(heights , n-1);
        heights[n-1]+=(int)(heights[n-1]*0.10);
        printf(" %d  ",heights[n-1]);
        
    }
}

int tallest(int heights[],int n){
    if(n == 1){
        return 0;
    }else{
        int max_i= tallest(heights,n-1);
        if(heights[n-1] > heights[max_i]){
            return n-1;
        }
        return max_i;
    }
}

int search(int heights[], int n, int target){
    if(n == 0){
        return -1;
    }else{
        if(heights[n-1] == target){
            return n-1;
        }
    }
    return search(heights,n-1,target);
}

int main(){
    int heights[6] = {45, 120, 78, 200, 95, 150};
    
    int n=6;
    printf("new heights: ");
    grow(heights,n);

    printf("\n");

    int Tallest = tallest(heights,n)+1;
    printf("tallest = %d", Tallest);

    printf("\n");

    printf("enter height to search");
    int search_h;
    scanf(" %d", &search_h);

    printf("\n");

    int found = search(heights,n,search_h)+1;
    printf("Tower %d is %dm",found,search_h);
}