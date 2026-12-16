/*
快速排序算法通过划分实现排序，每次划分时，设定一个枢轴元素，将待排
序序列分为左子序列和右子序列，左子序列的元素都小于枢轴元素，右子序列的
元素都大于或等于枢轴元素，然后分别对左子序列和右子序列进行快速排序。 
下面程序实现快速排序算法，其中函数Partition实对a[lef]~a[right]构成的序
列进行划分（以序列的第一个元素为枢轴），返回值为划分完成后枢轴元素的下
标。请完成并提交Partition的定义，该函数的原型如下： 
int partition(int a[], int left, int right); 
输入说明： 
输入的第一行只有一个正整数n（1<n≤1000），表示序列长度（即序列中整
数的个数），从第二行开始，接下来的n个整数表示该整数序列。整数之间以空
格或换行符号间隔。 
输出说明： 
在第一行上输出每次调用Partition所得到的枢轴元素下标，整数之间以一个
空格分隔。 
在第二行输出从小到大排列的n个元素，整数之间以一个空格分隔。 
输入数据示例：  
6 
23 15 4 18 35 11 
输出结果示例： 
4 11 15 18 23 35 
附： 
服务器端的不完整程序如下（供参考，仅提交partition函数的定义即可）： 
#include <stdio.h> 
#include <stdlib.h> 
int partition(int a[], int left, int right); 
void quicksort(int a[],int low,int high);  
int main() { 
int n, a[1001]; 
scanf("%d",&n); 
for(int i=0; i<n; i++) 
Page: 1/2 
scanf("%d",&a[i]); 
quicksort(a,0,n-1); 
printf("\n"); 
for(int i=0; i<n; i++) 
printf("%d ",a[i]); 
printf("\n"); 
return 0; 
}               
void quicksort(int a[],int low,int high)  {                             
if (low<high)  { 
int k = partition(a,low,high); 
printf("%d ", k); 
quicksort(a,low,k-1); 
quicksort(a,k+1,high); 
} 
} 
*/

#include <stdio.h>
#include <stdlib.h>

int partition(int a[], int left, int right);
void quicksort(int a[], int low, int high);

int main() {
    int n, a[1001];
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &a[i]);
    }
    quicksort(a, 0, n - 1);
    printf("\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", a[i]);
    }
    printf("\n");
    return 0;
}

void quicksort(int a[], int low, int high) {
    if (low < high) {
        int k = partition(a, low, high);
        printf("%d ", k);
        quicksort(a, low, k - 1);
        quicksort(a, k + 1, high);
    }
}

int partition(int a[], int left, int right) {
    int pivot = a[left];

    while(left < right){
        while(left < right && a[right] >= pivot){
            right--;
        }
        a[left] = a[right];
        while(left < right && a[left] < pivot){
            left++;
        }
        a[right] = a[left];
    }
    a[left] == pivot;
    return left;
}