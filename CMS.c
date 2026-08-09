#include <stdio.h>
#include <string.h>

struct Food {
    int id;
    char name[30];
    float price;
};

struct Order {
    char name[50];
    char phone[20];
    char item[30];
    int quantity;
    float totalPrice;
};

struct Food menu[100];
struct Order orders[100];

int foodCount = 0;
int totalOrders = 0;
float totalSales = 0;

int main() {

    FILE *fp;

    int choice;
    fp=fopen("menu.txt", "r");
    if(fp!=NULL)
    {
        while(fscanf(fp, "%d %s %f",
                     &menu[foodCount].id,
                     menu[foodCount].name,
                     &menu[foodCount].price) ==3)
        {
            foodCount++;
        }
        fclose(fp);
    }

    while (1) {

        printf("\n====================================\n");
        printf("      CANTEEN MANAGEMENT SYSTEM\n");
        printf("====================================\n");
        printf(" NUB Canteen \n");

        printf("1. Food Management\n");
        printf("2. Take Order\n");
        printf("3. Display Menu\n");
        printf("4. Daily Sales Report\n");
        printf("5. Exit\n");
        printf("Enter Choice: ");
        scanf("%d", &choice);

        switch (choice) {

        case 1: {
            int subChoice;

            printf("\n------ FOOD MANAGEMENT ------\n");
            printf("1. Add Food\n");
            printf("2. Delete Food\n");
            printf("3. Update Food\n");
            printf("4. Back\n");
            printf("Enter Choice: ");
            scanf("%d", &subChoice);

            if (subChoice == 1) {
                fp = fopen("menu.txt", "a");
                if (fp==NULL)
                {
                    printf("Error opening menu.\n");
                    break;
                }

                printf("\nEnter Food ID: ");
                scanf("%d", &menu[foodCount].id);

                printf("\nEnter Food Name: ");
                scanf("%s", menu[foodCount].name);

                printf("\nEnter Food Price: ");
                scanf("%f", &menu[foodCount].price);

                fprintf(fp, "%d %s %.2f\n",
                        menu[foodCount].id,
                        menu[foodCount].name,
                        menu[foodCount].price);

                foodCount++;

                printf("\nFood Added Successfully!\n");

                fclose(fp);
                break;
            }

            else if (subChoice == 2)
            {
                int id, found = 0;

                printf("Enter Food ID to Delete: ");
                scanf("%d", &id);

                for (int i = 0; i < foodCount; i++) {

                    if (menu[i].id == id) {

                        menu[i] = menu[foodCount - 1];
                        foodCount--;

                        found = 1;

                        printf("Food Deleted Successfully!\n");
                        break;
                    }
                }

                if (!found)
                {
                    printf("Food ID Not Found!\n");
                }
                else
                {
                    fp=fopen("menu.txt", "w");
                    if (fp==NULL)
                    {
                        printf("Error opening menu.\n");
                    }
                    else
                    {
                        for(int i=0; i< foodCount; i++)
                        {
                            fprintf(fp, "%d %s %.2f\n",
                                    menu[i].id,
                                    menu[i].name,
                                    menu[i].price);
                        }
                        fclose(fp);
                    }
                }
                break;
            }

            else if (subChoice == 3) {

                int id, found = 0;

                printf("Enter Food ID to Update: ");
                scanf("%d", &id);

                for (int i = 0; i < foodCount; i++) {

                    if (menu[i].id == id) {

                        printf("New Food Name: ");
                        scanf("%s", menu[i].name);

                        printf("New Food Price: ");
                        scanf("%f", &menu[i].price);

                        found = 1;

                        printf("Food Updated Successfully!\n");
                        break;
                    }
                }

                if (!found) {
                    printf("Food ID Not Found!\n");
                }
            }

            break;
        }

        case 2: {

            if (foodCount == 0) {
                printf("No Food Available In Menu!\n");
                break;
            }

            struct Order customer;
            int found = 0;
            float itemPrice = 0;

            printf("\nCustomer Name: ");
            scanf("%s", customer.name);

            printf("Phone Number: ");
            scanf("%s", customer.phone);

            printf("Item Name: ");
            scanf("%s", customer.item);

            printf("Quantity: ");
            scanf("%d", &customer.quantity);

            for (int i = 0; i < foodCount; i++) {

                if (strcmp(menu[i].name, customer.item) == 0) {

                    itemPrice = menu[i].price;
                    found = 1;
                    break;
                }
            }

            if (!found) {
                printf("Item Not Found In Menu!\n");
                break;
            }

            customer.totalPrice = itemPrice * customer.quantity;

            orders[totalOrders] = customer;

            totalSales += customer.totalPrice;
            totalOrders++;

            printf("\n================================\n");
            printf("          ORDER RECEIPT\n");
            printf("            Thank You\n");
            printf("================================\n");
            printf("Customer : %s\n", customer.name);
            printf("Phone    : %s\n", customer.phone);
            printf("Item     : %s\n", customer.item);
            printf("Quantity : %d\n", customer.quantity);
            printf("Price    : %.2f Tk\n", itemPrice);
            printf("Total    : %.2f Tk\n", customer.totalPrice);
            printf("================================\n");
            printf(" Order Taken Successfully!\n");
            printf("================================\n");

            break;
        }

        case 3: {

            if (foodCount!=0)
            {
              fp = fopen("menu.txt","r");

            printf("\n=========== MENU ===========\n");
            printf("ID\tName\t\tPrice\n");
            printf("---------------------------------\n");

            for (int i = 0; i < foodCount; i++) {

                fscanf(fp, "%d %s %.2f\n",
                       menu[i].id,
                       menu[i].name,
                       menu[i].price);

                printf("%d %s %.2f\n",
                       menu[i].id,
                       menu[i].name,
                       menu[i].price);
            }

            break;
            }
            else
            {
                printf("Menu Is Empty!\n");
                break;
            }



        }

        case 4: {

            printf("\n========== DAILY SALES ==========\n");
            printf("Total Orders : %d\n", totalOrders);
            printf("Total Sales  : %.2f Tk\n", totalSales);

            break;
        }

        case 5:
            printf("\nThank You For Using The System!\n");
            return 0;

        default:
            printf("Invalid Choice!\n");
        }
    }

    return 0;
}
//NUB
