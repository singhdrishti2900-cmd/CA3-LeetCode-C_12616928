void swap(int *b, int*c){
    int a = *b;
    *b = *c;
    *c = a;
}
void moveZeroes(int* nums, int numsSize) {
    for(int i=0;i<numsSize;i++){
        if(nums[i]==0){
            int j=i+1;
            for(;j < numsSize&&nums[j]==0;j++);
            if(j < numsSize&&nums[j]){
                swap(&nums[i],&nums[j]);
            }
        }
    }
    
}
