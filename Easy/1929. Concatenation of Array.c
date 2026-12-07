int* getConcatenation(int* nums, int numsSize, int* returnSize) {
    int* r=malloc(numsSize*8);
    for (int i=0;i<numsSize;i++){
        r[i]=nums[i];
        r[numsSize+i]=nums[i];
    }
    *returnSize=numsSize*2;
    return r;
}
