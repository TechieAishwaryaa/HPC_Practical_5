#include <stdio.h>
#include <omp.h>

int main() {
    int n, i;

    printf("Enter size of array: ");
    scanf("%d", &n);

    int arr[n], prefix[n], temp[n];

    printf("Enter %d elements:\n", n);
    for(i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
        prefix[i] = arr[i];
    }

    printf("Input Array: ");
    for(i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    for (int step = 1; step < n; step *= 2) {
        #pragma omp parallel for
        for (i = 0; i < n; i++) {
            if (i >= step)
                temp[i] = prefix[i] + prefix[i - step];
            else
                temp[i] = prefix[i];
        }

        #pragma omp parallel for
        for (i = 0; i < n; i++) {
            prefix[i] = temp[i];
        }
    }

    printf("Prefix Sum: ");
    for(i = 0; i < n; i++) {
        printf("%d ", prefix[i]);
    }
    printf("\n");

    return 0;
}



