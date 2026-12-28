#include <stdio.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char code[5];
    char *name;
    float price;
    float sale;
} Cassa1;

typedef struct {
    char code[5];
    char *name;
    float price;
    float sale;
    int count;
} Cassa2;

int main(void)
{
    // какие продукты есть в магазине
    Cassa1 cassa_cs[] = {
        {"0001", "Product A", 200.0, 10.0},
        {"0002", "Product B", 300.0, 20.0},
        {"0003", "Product C", 250.0, 30.0},
        {"0004", "Product D", 150.0, 40.0},
        {"0005", "Product E", 1500.0, 50.0}
    };


    const size_t product_count = sizeof(cassa_cs) / sizeof(cassa_cs[0]);

    // корзина покупателя
    Cassa2 basket[100] = {0};
    size_t basket_count = 0;

    // ввод кода продукта
    printf("Enter product code (or press Enter to exit):\n");
    while(1)
    {
        char input_code[5] = {0};
        char c;
        size_t i = 0;

        while ((c = (char)getchar()) != '\n' && c != EOF)
        {
            if (i < 4)
                input_code[i] = c;
            i++;
        }

        input_code[4] = '\0';

        // проверка на пустоту
        if (c == EOF || i == 0)
            break;

        if (i != 4)
        {
            printf("Error: the code must contain exactly 4 digits.\n");
            continue;
        }

        // проверка на цифры
        int valid = 1;
        for (size_t k = 0; k < 4; k++)
        {
            if (!isdigit(input_code[k]))
            {
                valid = 0;
                break;
            }
        }

        if (!valid)
        {
            printf("Error: the code must contain only digits.\n");
            continue;
        }

        // поиск по номеру штрих-кода
        size_t index = product_count;
        for (size_t j = 0; j < product_count; j++)
        {
            if (strcmp(input_code, cassa_cs[j].code) == 0)
            {
                index = j;
                break;
            }
        }


        if (index == product_count)
        {
            printf("Product not found\n");
            continue;
        }


        Cassa1 product = cassa_cs[index];
        int already_in_basket = 0;

        for (size_t i = 0; i < basket_count; i++)
        {
            if (strcmp(input_code, basket[i].code) == 0)
            {
                basket[i].count++;
                already_in_basket = 1;

                printf("Product found: %s - %.2f rub. - quantity %d - total %.2f rub.\n",
                       basket[i].name,
                       basket[i].price,
                       basket[i].count,
                       basket[i].price * basket[i].count);
                break;
            }
        }

        if (!already_in_basket)
        {
            if (basket_count >= sizeof(basket) / sizeof(basket[0]))
            {
                printf("Error: the basket is full.\n");
                continue;
            }


            strcpy(basket[basket_count].code, product.code);
            basket[basket_count].name = product.name;
            basket[basket_count].price = product.price;
            basket[basket_count].sale = product.sale;
            basket[basket_count].count = 1;

            printf("Product found: %s - %.2f rub. - quantity 1\n",
                   basket[basket_count].name,
                   basket[basket_count].price
                   );

            basket_count++;
        }
    }

    if (basket_count == 0)
    {
        printf("The purchase is empty.\n");
        return 0;
    }

    float gross_total = 0.0;
    float discount_total = 0.0;

    printf("\nCheck:\n");

    for (size_t j = 0; j < basket_count; j++)
    {
        size_t product_index = product_count;
        for (size_t k = 0; k < product_count; k++)
        {
            if (strcmp(basket[j].code, cassa_cs[k].code) == 0)
            {
                product_index = k;
                break;
            }
        }

        
        float item_gross = cassa_cs[product_index].price * basket[j].count;
        float item_discount = item_gross * basket[j].sale / 100.0f;
        float item_total = item_gross - item_discount;

        gross_total += item_gross;
        discount_total += item_discount;

        printf("%s - %.2f rub. - quantity %d - total %.2f rub.\n",
               basket[j].name,
               basket[j].price,
               basket[j].count,
               item_total);
    }

    printf("Total_cost: %.2f rub.\n", gross_total);
    printf("Discount: %.2f rub.\n", discount_total);
    printf("Amount_to_pay: %.2f rub.\n", gross_total - discount_total);

    return 0;
}