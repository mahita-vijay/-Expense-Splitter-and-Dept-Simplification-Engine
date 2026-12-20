#include <stdio.h>

// Structure to store each person's details
struct Person
{
    char name[30];       // Stores person's name
    float paid;          // Stores amount paid by the person
    float balance;       // Stores person's balance
};

// Function to calculate each person's balance
void calculateBalance(struct Person p[], int n, float share)
{
    struct Person *ptr;  // Pointer to access structure members

    for (int i = 0; i < n; i++)
    {
        ptr = &p[i];     // Pointer stores the address of each person

        // Balance = Amount paid - Equal share
        ptr->balance = ptr->paid - share;
    }
}

// Function to settle the payments
void minCashFlow(struct Person p[], int n)
{
    int creditor, debtor;
    float amount;

    while (1)   // Repeats until all payments are settled
    {
        creditor = -1;  // -1 means no creditor is selected yet.
                        // We use -1 because array indexes start from 0.

        debtor = -1;    // -1 means no debtor is selected yet.


        // Find the person who should receive money
        // and the person who should pay money
        for (int i = 0; i < n; i++)
        {
            if (p[i].balance > 0)   // Positive balance means the person should receive money
            {
                // Select the person with the highest positive balance
                if (creditor == -1 ||
                    p[i].balance > p[creditor].balance)
                {
                    creditor = i;   // Store the person's array index
                }
            }

            if (p[i].balance < 0)   // Negative balance means the person should pay money
            {
                // Select the person with the lowest negative balance
                if (debtor == -1 ||
                    p[i].balance < p[debtor].balance)
                {
                    debtor = i;     // Store the person's array index
                }
            }
        }

        // If either value is still -1, no suitable person was found
        // So, stop the payment process
        if (creditor == -1 || debtor == -1)
        {
            break;
        }

        // Create pointers to the selected people's balances
        float *credit = &p[creditor].balance;
        float *debt = &p[debtor].balance;

        // Find the smaller amount to settle
        if (*credit < -(*debt))
            amount = *credit;
        else
            amount = -(*debt);

        // Display who pays whom
        printf("%s pays %s: Rs.%.2f\n",
               p[debtor].name, p[creditor].name, amount);

        // Update balances using pointers
        *credit = *credit - amount;
        *debt = *debt + amount;
    }
}

int main()
{
    struct Person p[100];  // Array to store details of 100 people

    int n;
    float total = 0, share;

    // Get the number of people
    printf("Enter number of people: ");
    scanf("%d", &n);

    // Check whether the number entered is valid
    if (n <= 0 || n > 100)
    {
        printf("Invalid number of people");
        return 0;
    }

    // Get names and amounts paid by each person
    for (int i = 0; i < n; i++)
    {
        printf("\nEnter name: ");
        scanf("%29s", p[i].name);  // Read the person's name

        printf("Enter amount paid: ");
        scanf("%f", &p[i].paid);   // Read the amount paid

        total = total + p[i].paid; // Add the amount to total expense
    }

    // Calculate the equal share for each person
    share = total / n;

    printf("\nTotal Expense = Rs.%.2f\n", total);
    printf("Equal Share = Rs.%.2f\n", share);

    // Call function to calculate everyone's balance
    calculateBalance(p, n, share);

    // Display each person's balance
    printf("\n--- Net Balance ---\n");

    for (int i = 0; i < n; i++)
    {
        printf("%s : Rs.%.2f\n",
               p[i].name, p[i].balance);
    }

    // Call function to settle the payments
    printf("\n--- Payments ---\n");

    minCashFlow(p, n);

    return 0;  // End the program
}
