nt findNumbers(const int nums[],int size){
    int count=0;
    for(int i=0;i<size;i++){
        int number = nums[i];
        int digits = 0;
    do{
        digits++;
        number /= 10;
    }while(number>0);
    if(digits %2 == 0){
        count++;
    }
    }
    return count;
}
