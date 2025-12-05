#include <stdio.h>

typedef struct
{
   int id;
   int qty;
   char expiry[15];
} inventory;

typedef struct
{
   int id;
   char name[30];
   int qty;
   char confirm_date[15];
   int parts_id;
} sales;

typedef struct
{
   int id;
   int item_id;
   int req_qty;
   int production_days;
} parts;

int main()
{
   FILE *file;

   file = fopen("inventory.txt", "w");
   if (file == NULL)
   {
      printf("Error opening inventory file!\n");
      return 1;
   }
   fprintf(file,
           "1,23,2023-12-31\n"
           "2,25,2023-01-15\n"
           "3,19,2023-01-20\n");
   fclose(file);

   file = fopen("inventory.txt", "a");
   if (file == NULL)
   {
      printf("Error opening inventory file for appending!\n");
      return 1;
   }
   fprintf(file,
           "4,40,2024-06-30\n"
           "5,52,2024-07-15\n"
           "6,61,2024-08-20\n"
           "7,79,2024-09-25\n"
           "8,24,2024-10-30\n"
           "9,92,2024-11-15\n"
           "10,10,2024-12-31\n");
   fclose(file);

   file = fopen("Sales_order.txt", "w");
   if (file == NULL)
   {
      printf("Error opening sales file!\n");
      return 1;
   }
   fprintf(file,
           "1,Chandan,25,2023-12-31,101\n"
           "2,Rahul,32,2023-01-15,102\n"
           "3,Ram,35,2023-01-20,103\n"
           "4,Shyam,49,2024-06-30,101\n"
           "5,Mohan,55,2024-07-15,102\n"
           "6,Sohan,66,2024-08-20,103\n"
           "7,Deepak,79,2024-09-25,104\n"
           "8,Anil,81,2024-10-30,105\n"
           "9,Vijay,97,2024-11-15,106\n"
           "10,Amit,102,2024-12-31,101\n");
   fclose(file);

   file = fopen("parts.txt", "w");
   if (file == NULL)
   {
      printf("Error opening parts file!\n");
      return 1;
   }
   fprintf(file,
           "101,1,11,5\n"
           "102,2,15,7\n"
           "103,3,29,10\n"
           "104,4,21,12\n"
           "105,5,34,14\n"
           "106,6,32,16\n"
           "107,7,41,18\n"
           "108,8,45,20\n"
           "109,9,59,22\n"
           "110,10,108,24\n");
   fclose(file);

   FILE *inventoryFile = fopen("inventory.txt", "r");
   if (!inventoryFile)
   {
      perror("Failed to open 'inventory.txt'");
      return 1;
   }

   FILE *salesFile = fopen("Sales_order.txt", "r");
   if (!salesFile)
   {
      perror("Failed to open 'Sales_order.txt'");
      fclose(inventoryFile);
      return 1;
   }

   FILE *partsFile = fopen("parts.txt", "r");
   if (!partsFile)
   {
      perror("Failed to open 'parts.txt'");
      fclose(inventoryFile);
      fclose(salesFile);
      return 1;
   }

   FILE *out = fopen("order_output.txt", "w");
   if (!out)
   {
      perror("Failed to create 'order_output.txt'");
      fclose(inventoryFile);
      fclose(salesFile);
      fclose(partsFile);
      return 1;
   }

   fprintf(out, "ID\t\tRequired Qty\t\tWeek1\t\tWeek2\t\tWeek3\t\tWeek4\t\tWeek5\t\tWeek6\t\tWeek7\n");

   inventory inv;
   sales s;
   parts p;

   while (fscanf(inventoryFile, "%d,%d,%14s", &inv.id, &inv.qty, inv.expiry) == 3 &&
          fscanf(salesFile, "%d,%29[^,],%d,%14[^,],%d", &s.id, s.name, &s.qty, s.confirm_date, &s.parts_id) == 5 &&
          fscanf(partsFile, "%d,%d,%d,%d",
                 &p.id, &p.item_id, &p.req_qty, &p.production_days) == 4)
   {
      int order_qty = s.qty - inv.qty;
      s.id = p.id;

      int weeks = p.production_days / 7;
      if (p.production_days % 7 != 0)
         weeks += 1;

      if (weeks < 1)
         weeks = 1;
      if (weeks > 7)
         weeks = 7;

      int w1 = 0, w2 = 0, w3 = 0, w4 = 0, w5 = 0, w6 = 0, w7 = 0;

      if (order_qty > 0)
      {
         int week = order_qty / weeks;
         int remaining_qty = order_qty % weeks;

         int w[7] = {0, 0, 0, 0, 0, 0, 0};

         for (int i = 0; i < weeks && i < 7; i++)
         {
            w[i] = week;
            if (remaining_qty > 0)
            {
               w[i]++;
               remaining_qty--;
            }
         }

         w1 = w[0];
         w2 = w[1];
         w3 = w[2];
         w4 = w[3];
         w5 = w[4];
         w6 = w[5];
         w7 = w[6];
      }

      fprintf(out, "%d\t\t%d\t\t\t\t\t\t%d\t\t\t%d\t\t\t%d\t\t\t%d\t\t\t%d\t\t\t%d\t\t\t%d\n", p.id, order_qty, w1, w2, w3, w4, w5, w6, w7);
   }

   fclose(inventoryFile);
   fclose(salesFile);
   fclose(partsFile);
   fclose(out);

   printf("order_output.txt created successfully.\n");
   return 0;
}