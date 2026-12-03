
#include <stdio.h>

void inputstock(int arr[], int size) {
    int i;

    for(i = 0; i < size; i++) {
        do {
            printf("Stock for product %d: ", i + 1);
            scanf("%d", &arr[i]);

            if(arr[i] < 0) {
                printf("Stock cannot be negative!\n");
            }

        } while(arr[i] < 0);
    }
}

int totalstock(int arr[], int size) {
    int total = 0, i;

    for(i = 0; i < size; i++) {
        total += arr[i];
    }

    return total;
}

void findlowstock(int arr[], int size) {
    int i, count = 0;

    for(i = 0; i < size; i++) {
        if(arr[i] < 5) {
            printf("Product %d: %d\n", i + 1, arr[i]);
            count++;
        }
    }

    if(count == size) {
        printf("All products are low in stock\n");
    }
    else if(count == 0) {
        printf("No low stock products\n");
    }
}

void sortstock(int arr[], int size) {
    int i, temp, j;

    for(i = 0; i < size - 1; i++) {
        for(j = 0; j < size - 1 - i; j++) {
            if(arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void updatestock(int *item) {
    int value;

    do {
        printf("Enter new stock quantity: ");
        scanf("%d", &value);

        if(value < 0) {
            printf("Stock cannot be negative!\n");
        }

    } while(value < 0);

    *item = value;
}

int main(void) {

    int size = 8;
    int stock[8], index, i, low = 0;

    inputstock(stock, size);

    printf("\nInitial low stock products:\n");

    findlowstock(stock, size);

    do {
        printf("\nChoose product index (1-8): ");
        scanf("%d", &index);

        if(index < 1 || index > size) {
            printf("Invalid product index!\n");
        }

    } while(index < 1 || index > size);

    updatestock(&stock[index - 1]);

    sortstock(stock, size);

    printf("\nSorted updated stock:\n");

    for(i = 0; i < size; i++) {
        printf("%d ", stock[i]);

        if(stock[i] < 5) {
            low++;
        }
    }

    printf("\nTotal stock: %d", totalstock(stock, size));

    printf("\nNumber of low stock items: %d", low);

    if(low == size) {
        printf("\nAll products are low in stock");
    }
    else if(low == 0) {
        printf("\nNo low stock products");
    }

    return 0;
}
