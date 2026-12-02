#include<stdio.h>

void buildScores(int change[],int score[],int i,int n,int current){
    if(i == n){
        return;
    }else{
        score[i] = current + change[i];
        buildScores(change,score,i+1,n,score[i]);
    }
}

int countLow(int score[],int n){
    if(n == 0){
        return 0;
    }else{
        if(score[n-1]<50){
            return 1+countLow(score,n-1);
        }else{
            return countLow(score,n-1);
        }
    }
}

void reverse(int arr[],int left, int right){
    if(left>= right){
        return;
    }else{
        int temp = arr[left];
        arr[left] = arr[right];
        arr[right] = temp;
        reverse(arr,left+1,right-1);
    }
}

int main(){
    int change[10]={+5, -8, -10, -12, +4, +6, +3, +7, -2, +5};
    int score[10];
    int start=70;
    int n = 10;

    buildScores(change,score,0,n,start);
    printf("Daily scores: ");
    for(int j=0; j< n; j++){
        printf("%d ", score[j]);
    }
    printf("\n");

    int low = countLow(score,n);
    printf("Days below 50: %d\n",low);

    reverse(score,0,9);
    printf("Latest first: ");
    for(int j=0;j<n;j++){
        printf("%d ",score[j]);
    }
    printf("\n");
}