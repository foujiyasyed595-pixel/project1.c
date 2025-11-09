#include<stdio.h>
#include<string.h>

#define MAX 30

//structure to store flower details
struct Flower
{
    int serialNo;
    char productID[10];
    char name[30];
    char category[20];
    float price;
    int stock;
    int soldToday;
};

struct Flower shop[MAX];
int count=0;

//Function declarations
void loadFlowers();
void displayFlowers();
void showUnavailable();
void sellFlower();
void saveToFile();

int main()
{
    int choice;
    float totalRevenue=0;
    int totalSold=0;

    printf("\n==========PETAL PARADISE FLOWER SHOP========== \n");
    printf("Owner:Syed Foujiya\n");
    printf("Timings:Monday-Sunday,08:00 AM to 09:00 PM\n");
    printf("Location:Available to all states\n");
    printf("================\n");

    loadFlowers(); //Load 50 flowers initially
    while(1){
        printf("\n-------MENU--------\n");
        printf("1.Display All Flowers\n");
        printf("2.Sell Flower(Generate Bill)\n");
        printf("3.Show Unavailable Flowers\n");
        printf("4.Save Records to File\n");
        printf("5.Exit\n");
    printf("--------------\n");
        printf("Enter your choice:");
        scanf("%d",&choice);

        switch(choice)
        {
        case 1:
            displayFlowers();
            break;
        case 2:
            sellFlower();
            break;
        case 3:
            showUnavailable();
            break;
        case 4:
            saveToFile();
            break;
        case 5:
            printf("\nThankyou for visiting Petal Paradise\n");
            saveToFile();
            return 0;
        default:
            printf("Invalid choice!Try again.\n");
        }
    }

    return 0;
}

//Load 30 flowers into array void loadFlowers()
void loadFlowers(){
    char *names[MAX]={
        "Rose","Lily","Tulip","Marigold","Jasmine","Lotus",
        "Sunflower","Daisy","Orchid","Hibiscus","Carnation",
        "Lavender","Chrysanthemum","Magnolia","Daffodil","Peony",
        "Iris","Camellia","Poppy","Geranium","Hydrangea","Anthurium",
        "Azalea","Begonia","Bluebell","Buttercup","Calendula","Dahlia",
        "Gardenia","Snapdragon"
    };
    char *categories[MAX]={
        "Single","Bouquet","Single","Bouquet","Single","Single",
        "Single","Bouquet","Single","Bouquet",
        "Bouquet","Single","Bouquet","Single","Single","Bouquet",
        "Single","Bouquet","Single","Single",
        "Bouquet","Single","Bouquet","Bouquet","Single","Single",
        "Bouquet","Bouquet","Single","Single"
    };

    float prices[MAX]=
    {
        30,120,40,80,20,50,25,70,100,60,
        90,75,85,95,30,150,40,110,25,35,
        130,60,125,55,45,20,85,70,90,40

    };

    int stocks[MAX]=
    {
        10,0,15,8,20,12,18,9,6,5,
        7,11,0,10,12,0,15,8,20,0,
        10,7,6,9,14,10,5,8,0,11
    };

    for (int i = 0; i < MAX; i++) {
        shop[i].serialNo = i + 1;
        sprintf(shop[i].productID, "F%03d", i + 1);
        strcpy(shop[i].name, names[i]);
        strcpy(shop[i].category, categories[i]);
        shop[i].price = prices[i];
        shop[i].stock = stocks[i];
        shop[i].soldToday = 0;
        count++;
    }
}

// Display all flower records
void displayFlowers() {
    printf("\n%-5s %-8s %-20s %-12s %-8s %-8s\n", "S.No", "ProdID", "Flower Name", "Category", "Price", "Stock");
    printf("--------------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-5d %-8s %-20s %-12s %-8.2f %-8d\n",
               shop[i].serialNo, shop[i].productID, shop[i].name, shop[i].category,
               shop[i].price, shop[i].stock);
    }
}

// Sell flower and generate bill
void sellFlower() {
    char id[10];
    int qty, found = 0;
    float bill = 0;

    printf("\nEnter Product ID to sell: ");
    scanf("%s", id);

    for (int i = 0; i < count; i++) {
        if (strcmp(shop[i].productID, id) == 0) {
            found = 1;
            if (shop[i].stock == 0) {
                printf("\nSorry! %s is currently unavailable.\n", shop[i].name);
                return;
            }
            printf("Enter quantity: ");
            scanf("%d", &qty);

            if (qty > shop[i].stock) {
                printf("Not enough stock available!\n");
                return;
            }

            shop[i].stock -= qty;
            shop[i].soldToday += qty;
            bill = qty * shop[i].price;

            printf("\n-------- BILL --------\n");
            printf("Flower: %s\nQuantity: %d\nTotal: ₹%.2f\n", shop[i].name, qty, bill);
            printf("----------------------\n");
            return;
        }
    }
    if (!found)
        printf("\nInvalid Product ID!\n");
}

// Show unavailable flowers
void showUnavailable() {
    int none = 1;
    printf("\nUnavailable Flowers:\n");
    for (int i = 0; i < count; i++) {
        if (shop[i].stock == 0) {
            printf("%-20s (Product ID: %s)\n", shop[i].name, shop[i].productID);
            none = 0;
        }
    }
    if (none)
        printf("All flowers are available.\n");
}

// Save all data to file
void saveToFile() {
    FILE *fp = fopen("petalparadise.txt", "w");
    if (fp == NULL) {
        printf("Error saving file!\n");
        return;
    }

    int totalSold = 0;
    float totalRevenue = 0;

    fprintf(fp, "=============== PETAL PARADISE DAILY RECORD ===============\n");
    fprintf(fp, "Owner: Syed Foujiya | Timings: 08:00 AM - 09:00 PM\n\n");
    fprintf(fp, "%-5s %-8s %-20s %-12s %-8s %-8s\n", "S.No", "ProdID", "Flower Name", "Category", "Price", "Stock");
    fprintf(fp, "-------------------------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        fprintf(fp, "%-5d %-8s %-20s %-12s %-8.2f %-8d\n",
                shop[i].serialNo, shop[i].productID, shop[i].name, shop[i].category,
                shop[i].price, shop[i].stock);
        totalSold += shop[i].soldToday;
        totalRevenue += shop[i].soldToday * shop[i].price;
    }

    fprintf(fp, "\nTotal Flowers Sold Today: %d\n", totalSold);
    fprintf(fp, "Total Daily Revenue: ₹%.2f\n", totalRevenue);

    fprintf(fp, "\nUnavailable Flowers:\n");
    for (int i = 0; i < count; i++) {
        if (shop[i].stock == 0)
            fprintf(fp, "%-20s (Product ID: %s)\n", shop[i].name, shop[i].productID);
    }

    fclose(fp);
    printf("\nRecords saved to 'petalparadise.txt' successfully!\n");
}





















