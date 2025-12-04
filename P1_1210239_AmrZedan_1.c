// P(#1): Amr Zedan - 1210239 - S.1 - Dr. Ahmed Abusnaina
#include <stdio.h>
#include <stdlib.h>

#define ADDITION 0
#define SUBTRACTION 1
#define MULTIPLICATION 2
#define DIVISION 3
#define FILENAME_SIZE 1024

typedef struct node *List;
typedef List Position;

struct node
{
    List Prev;
    int Data;
    List Next;
};

// Linked List Functions
List make_empty(List);
void insert_begin(int, List);
void insert_end(int, List);
void print_list(List);
void print_result(List);
void delete_list(List);
int size(List);
int equal(List, List);
List copy_list(List);
List absolute_value(List L);
List ReverseList(List list);

// Operation Functions
List add(List, List);
List subtract(List, List);
List multiply(List, List);
List divide(List, List);

// Special Functions
int isNegative(List);
int isGreaterThan(List, List);
int isZero(List);
void handle_operation(List, List, int);
void handle_output_file(List, List, int, FILE *file);
int char_to_int(char);
void remove_zeros(List);
List absolute_value(List L);
List multiply_by_digit(List num, int);
int successive_subtraction(List, List);
void display_menu();
int count_numbers(FILE *file);
List *read_file(FILE *file, int);
int isDigit(int);
List get_number_by_index(List *, int);
void print_numbers(List *, int);
void fprint_list(List L, FILE *file);
void fprint_result(List L, FILE *file);

int main()
{
    printf("====================================\n");
    printf(".:::: Large Integer Calculator ::::.\n");
    printf("====================================\n");

    FILE *file;
    char file_name[FILENAME_SIZE];
    int number_of_lists;
    List *numbers;

    do
    {
        printf("Enter File Name [Must include .txt] ==> ");
        scanf("%s", file_name);
        file = fopen(file_name, "r");
        number_of_lists = count_numbers(file); // The number of numbers read from the file
        file = fopen(file_name, "r");
        numbers = read_file(file, number_of_lists); // Array of numbers that are read from the file
    } while (file == NULL);

    print_numbers(numbers, number_of_lists); // Show all numbers that you read from the file

    List num1List = make_empty(NULL);
    List num2List = make_empty(NULL);

    int option, choose1, choose2;
    display_menu(); // Show a list of options to the user

    while (option != 7)
    {
        printf("\nEnter The Operation ==> ");
        scanf("%d", &option);

        if (option == 1) // To choose Two Number From The List
        {
            printf("Enter The Index Of The 1st Number: ");
            scanf("%d", &choose1);
            num1List = get_number_by_index(numbers, choose1);
            print_list(num1List);

            printf("Enter The Index Of The 2nd Number: ");
            scanf("%d", &choose2);
            num2List = get_number_by_index(numbers, choose2);
            print_list(num2List);
        }
        else if (option == 2) // Addition OP
        {
            FILE *output_file = fopen("output.txt", "a");
            printf("ADDITION = ");
            handle_operation(num1List, num2List, ADDITION);
            handle_output_file(num1List, num2List, ADDITION, output_file);
            fclose(output_file);
        }
        else if (option == 3) // Subtraction OP
        {
            FILE *output_file = fopen("output.txt", "a");
            printf("SUBTRACTION = ");
            handle_operation(num1List, num2List, SUBTRACTION);
            handle_output_file(num1List, num2List, SUBTRACTION, output_file);
            fclose(output_file);
        }
        else if (option == 4) // Multiplication OP
        {
            FILE *output_file = fopen("output.txt", "a");
            printf("MULTIPLICATION = ");
            handle_operation(num1List, num2List, MULTIPLICATION);
            handle_output_file(num1List, num2List, MULTIPLICATION, output_file);
            fclose(output_file);
        }
        else if (option == 5) // Division OP
        {
            // successive_subtraction(num1List, num2List);
            // printf("\ng = %d\n", g);
            FILE *output_file = fopen("output.txt", "a");
            printf("DIVISION : ");
            handle_operation(num1List, num2List, DIVISION);
            // handle_output_file(num1List, num2List, DIVISION, output_file);
            fclose(output_file);
        }
        else if (option == 6) // End Program
        {
            printf("Exiting Program...\n");
            exit(0);
        }
        else
            printf("No Such Operation! Please Try Again \n");
    }

    return 0;
}

List make_empty(List L)
{
    if (L != NULL)
        delete_list(L);

    L = (List)malloc(sizeof(struct node));

    if (L == NULL)
    {
        printf("The List Is Already Empty!\n");
        exit(0);
    }

    L->Prev = NULL;
    L->Next = NULL;

    return L;
}

void insert_begin(int Value, List L)
{
    Position new_node = (List)malloc(sizeof(struct node));
    new_node->Data = Value;
    new_node->Next = NULL;

    if (L->Next == NULL)
    {
        new_node->Prev = NULL;
        L->Next = new_node;
    }
    else
    {
        L->Next->Prev = new_node;
        new_node->Next = L->Next;
        new_node->Prev = L;
        L->Next = new_node;
    }
}

void insert_end(int Value, List L)
{
    Position new_node = (List)malloc(sizeof(struct node));
    new_node->Data = Value;
    new_node->Next = NULL;

    if (L->Next == NULL)
    {
        new_node->Prev = NULL;
        L->Next = new_node;
    }
    else
    {
        Position current = L->Next;
        while (current->Next != NULL)
        {
            current = current->Next;
        }
        current->Next = new_node;
        new_node->Prev = current;
    }
}

void print_list(List L)
{
    Position current_node;
    if (L->Next == NULL)
        printf("The List Is Empty");
    else
    {
        if (isNegative(L))
            printf("-");

        current_node = L->Next->Next;

        while (current_node != NULL)
        {
            printf("%d", current_node->Data);
            current_node = current_node->Next;
        }
    }
    printf("\n");
}

void print_result(List L)
{
    Position current_node;
    if (L->Next == NULL)
        printf("The List Is Empty");
    else
    {
        current_node = L->Next;

        while (current_node != NULL)
        {
            printf("%d", current_node->Data);
            current_node = current_node->Next;
        }
    }
    printf("\n");
}

List add(List num1, List num2)
{
    List num1_List = ReverseList(num1); // To read the numbers from right to left
    List num2_List = ReverseList(num2);

    List result = make_empty(NULL);
    int carry = 0;

    Position p1 = num1_List->Next;
    Position p2 = num2_List->Next;

    while (p1 != NULL || p2 != NULL)
    {
        if (carry > 0)
            p1->Data = p1->Data + carry;

        int sum = 0;
        if (p1 != NULL)
        {
            sum += p1->Data;
            p1 = p1->Next;
        }
        if (p2 != NULL)
        {
            sum += p2->Data;
            p2 = p2->Next;
        }

        carry = sum / 10;
        int digit = sum % 10;
        insert_begin(digit, result);
    }

    if (carry > 0)
        insert_begin(carry, result);

    return result;
}

List subtract(List num1, List num2)
{
    List num1_List = ReverseList(num1);
    List num2_List = ReverseList(num2);
    List result = make_empty(NULL);
    int borrow = 0;

    if (equal(num1_List, num2_List)) // If the two numbers are equal ==> print (0)
    {
        insert_begin(0, result);
        return result;
    }

    Position p1 = num1_List->Next;
    Position p2 = num2_List->Next;

    while (p1 != NULL || p2 != NULL)
    {
        int diff = borrow;
        if (p1 != NULL)
        {
            diff += p1->Data;
            p1 = p1->Next;
        }
        if (p2 != NULL)
        {
            diff -= p2->Data;
            p2 = p2->Next;
        }

        if (diff < 0)
        {
            Position temp = p1;
            while (temp != NULL && temp->Data == 0)
            {
                temp->Data = 9;
                temp = temp->Next;
            }
            if (temp != NULL)
                temp->Data -= 1;

            diff += 10;
        }

        insert_begin(diff, result);
    }

    remove_zeros(result); // Delete zeros at the beginning of the result

    delete_list(num1_List);
    delete_list(num2_List);
    return result;
}

List multiply(List num1, List num2)
{
    List num1_List = ReverseList(num1);
    List num2_List = ReverseList(num2);
    List result = make_empty(NULL);
    insert_begin(0, result);

    int carry = 0;

    Position p2 = num2_List->Next;
    int zeroCount = 0;

    while (p2 != NULL)
    {
        List partialResult = make_empty(NULL);
        Position p1 = num1_List->Next;

        // Insert zeros for each digit in the second number
        for (int i = 0; i < zeroCount; i++)
            insert_begin(0, partialResult);

        while (p1 != NULL)
        {
            int prod = p1->Data * p2->Data + carry;
            carry = prod / 10;
            int digit = prod % 10;
            insert_begin(digit, partialResult);
            p1 = p1->Next;
        }

        if (carry > 0)
            insert_begin(carry, partialResult);

        p2 = p2->Next;
        carry = 0;

        zeroCount++; // Increment zero count for the next iteration

        result = add(partialResult, result);
    }

    return result;
}

List divide(List dividend, List divisor)
{
    List num1_copy = ReverseList(ReverseList(dividend));
    List num2_copy = ReverseList(ReverseList(divisor));
    List quotient = make_empty(NULL);
    List partial_dividend = make_empty(NULL);

    Position p = num1_copy->Next->Next;
    while (p != NULL)
    {
        insert_end(p->Data, partial_dividend);
        p = p->Next;

        int count = 0;
        List temp = make_empty(NULL);

        do
        {
            insert_end(count, temp);
            count++;
            delete_list(temp);
            temp = multiply(num2_copy, temp);
        } while (isGreaterThan(partial_dividend, temp) || equal(temp, partial_dividend));

        count--;
        delete_list(temp);
        temp = make_empty(NULL);
        insert_end(count, quotient);

        temp = multiply(num2_copy, make_empty(NULL));

        partial_dividend = subtract(partial_dividend, temp);
        delete_list(temp);
    }

    delete_list(partial_dividend);

    return quotient;
}

void delete_list(List L)
{
    Position current_node, next_node;

    current_node = L->Next;

    while (current_node != NULL)
    {
        next_node = current_node->Next;
        free(current_node);
        current_node = next_node;
    }

    L->Next = NULL;
}

int isNegative(List L)
{
    if (L->Next != NULL && L->Next->Data == -1)
        return 1; // Number is negative
    else
        return 0; // Number is non-negative
}

List copy_list(List originalList)
{
    List newList = make_empty(NULL);

    Position current = originalList;
    while (current != NULL)
    {
        insert_end(current->Data, newList);
        current = current->Next;
    }

    return newList;
}

void handle_operation(List num1, List num2, int OP)
{
    if (OP == ADDITION)
    {
        if (isZero(num1) || isZero(num2))
        {
            if ((isZero(num1) && isNegative(num2)) || (isZero(num2) && isNegative(num1)))
            {
                printf("-");
                print_result(add(absolute_value(num1), absolute_value(num2)));
            }
            else
                print_result(add(absolute_value(num1), absolute_value(num2)));
        }

        else if (!isNegative(num1) && !isNegative(num2))
        {
            if ((equal(absolute_value(num1), absolute_value(num2))) || (isGreaterThan(absolute_value(num1), absolute_value(num2))))
                print_result(add(absolute_value(num1), absolute_value(num2)));

            else if (isGreaterThan(absolute_value(num2), absolute_value(num1)))
                print_result(add(absolute_value(num2), absolute_value(num1)));
        }

        else if (isNegative(num1) && isNegative(num2))
        {
            printf("-");
            if ((equal(absolute_value(num1), absolute_value(num2))) || ((isGreaterThan(absolute_value(num1), absolute_value(num2)))))
                print_result(add(absolute_value(num1), absolute_value(num2)));

            else if (isGreaterThan(num2, num1))
                print_result(add(absolute_value(num2), absolute_value(num1)));
        }

        else if ((isNegative(num1) && !isNegative(num2)) || (!isNegative(num1) && isNegative(num2)))
        {
            if (equal(absolute_value(num1), absolute_value(num2)))
                printf("0\n");

            else if ((isGreaterThan(absolute_value(num1), absolute_value(num2)) && isNegative(num1)))
            {
                printf("-");
                print_result(subtract(absolute_value(num1), absolute_value(num2)));
            }
            else if ((isGreaterThan(absolute_value(num2), absolute_value(num1)) && isNegative(num2)))
            {
                printf("-");
                print_result(subtract(absolute_value(num2), absolute_value(num1)));
            }
            else
                print_result(subtract(absolute_value(num2), absolute_value(num1)));
        }
    }

    else if (OP == SUBTRACTION)
    {
        if (isZero(num1) || isZero(num2))
        {
            if (isZero(num1) && !isNegative(num2) || isZero(num2) && isNegative(num1))
            {
                printf("-");
                print_result(add(absolute_value(num1), absolute_value(num2)));
            }
            else if (isZero(absolute_value(num1)) && isNegative(num2))
                print_result(add(absolute_value(num1), absolute_value(num2)));
            else
                print_result(add(absolute_value(num1), absolute_value(num2)));
        }

        else if (!isNegative(num1) && !isNegative(num2))
        {
            if (equal(absolute_value(num1), absolute_value(num2)))
                printf("0\n");

            else if (isGreaterThan(num1, num2))
                print_result(subtract(absolute_value(num1), absolute_value(num2)));

            else if (isGreaterThan(num2, num1))
            {
                printf("-");
                print_result(subtract(absolute_value(num2), absolute_value(num1)));
            }
        }

        else if (isNegative(num1) && isNegative(num2))
        {
            if (equal(absolute_value(num1), absolute_value(num2)))
                printf("0\n");

            else if (isGreaterThan(absolute_value(num1), absolute_value(num2)))
            {
                printf("-");
                print_result(subtract(absolute_value(num1), absolute_value(num2)));
            }
            else if (isGreaterThan(absolute_value(num2), absolute_value(num1)))
                print_result(subtract(absolute_value(num2), absolute_value(num1)));
        }

        else
        {
            if (((equal(absolute_value(num1), absolute_value(num2))) && (isNegative(num2))))
                print_result(add(absolute_value(num1), absolute_value(num2)));

            else if (((equal(absolute_value(num1), absolute_value(num2))) && (isNegative(num1))))
            {
                printf("-");
                print_result(add(absolute_value(num1), absolute_value(num2)));
            }

            else if (isGreaterThan(num1, num2))
                print_result(add(absolute_value(num1), absolute_value(num2)));

            else if (isGreaterThan(num2, num1))
            {
                printf("-");
                print_result(add(absolute_value(num2), absolute_value(num1)));
            }
        }
    }

    else if (OP == MULTIPLICATION)
    {
        if (isZero(num1) || isZero(num2))
            printf("0");

        else if ((!isNegative(num1) && !isNegative(num2)) || (isNegative(num1) && isNegative(num2)))
            print_result(multiply(absolute_value(num1), absolute_value(num2)));

        else
        {
            printf("-");
            print_result(multiply(absolute_value(num1), absolute_value(num2)));
        }
    }

    else if (OP == DIVISION)
    {
        if (isZero(num2) && (isNegative(num1) || !isNegative(num1)))
            printf("Error: Division by zero !\n");
        else if (isZero(num1) && (isNegative(num2) || !isNegative(num2)))
            printf("0\n");
        else if (equal(absolute_value(num1), absolute_value(num2)) && ((!isNegative(num1) && !isNegative(num2)) || (isNegative(num1) && isNegative(num2))))
            printf("1\n");
        else if (equal(absolute_value(num1), absolute_value(num2)) && ((isNegative(num1) && !isNegative(num2)) || (!isNegative(num1) && isNegative(num2))))
            printf("-1\n");
        else if ((!isNegative(num1) && !isNegative(num2)) || (isNegative(num1) && isNegative(num2)))
            divide(num1, num2);
        else
        {
            // printf("-");
            // divide(absolute_value(num1), absolute_value(num2));
        }
    }
}

int isGreaterThan(List num1, List num2)
{
    Position p1 = num1;
    Position p2 = num2;

    if (size(num1) > size(num2))
        return 1;
    else if (size(num1) < size(num2))
        return 0;
    else if (size(num1) == size(num2))
    {
        // Find the first differing digit
        while (p1 != NULL)
        {
            if (p1->Data < p2->Data)
                return 0;
            else if (p1->Data > p2->Data)
                return 1;

            p1 = p1->Next;
            p2 = p2->Next;
        }
    }
    return 0;
}

int isZero(List num)
{
    Position current = num->Next->Next;
    while (current != NULL)
    {
        if (current->Data != 0)
        {
            return 0; // Number is not zero
        }
        current = current->Next;
    }
    return 1; // Number is zero
}

int size(List L)
{
    Position current_node = L->Next;
    int count = 0;
    while (current_node != NULL)
    {
        count++;
        current_node = current_node->Next;
    }
    return count;
}

int equal(List L1, List L2)
{
    Position P1 = L1->Next;
    Position P2 = L2->Next;

    if (L1 == NULL && L2 == NULL)
        return 1;

    else if (L1 == NULL || L2 == NULL)
        return 0;

    if (size(L1) != size(L2))
        return 0;

    while (P1 != NULL && P2 != NULL)
    {
        if (P1->Data != P2->Data)
            return 0;

        P1 = P1->Next;
        P2 = P2->Next;
    }
    return 1; // if the lists are identical
}

List absolute_value(List L)
{
    List newList = make_empty(NULL);
    Position current_node = L->Next->Next;

    while (current_node != NULL)
    {
        insert_end(current_node->Data, newList);
        current_node = current_node->Next;
    }

    remove_zeros(newList);
    return newList;
}

int char_to_int(char c)
{
    return c - '0';
}

void remove_zeros(List L)
{
    Position p = L->Next;
    Position q;

    while (p->Next != NULL && p->Data == 0)
    {
        q = p->Next;
        q->Prev = L;
        q->Next = p->Next->Next;
        free(p);
        p = q;
    }

    // Check if there is only a single zero after the group of zeros
    if (p->Next != NULL && p->Data == 0 && p->Next->Next == NULL)
    {
        free(p->Next);
    }

    L->Next = p;
}

List multiply_by_digit(List num, int digit) // To multiply the list with one digit
{
    List num_List = ReverseList(num);
    List result = make_empty(NULL);
    int carry = 0;
    Position p = num_List->Next;

    while (p != NULL)
    {
        int prod = p->Data * digit + carry;
        carry = prod / 10;
        int digitResult = prod % 10;
        insert_begin(digitResult, result);
        p = p->Next;
    }

    if (carry > 0)
        insert_begin(carry, result);

    return result;
}

int count_numbers(FILE *file)
{
    int count_Line = 0, c;
    while ((c = fgetc(file)) != EOF)
    {
        if (c == '\n' || c == '\t' || c == ' ')
        {
            count_Line++;
        }
    }

    fclose(file);
    return count_Line;
}

void display_menu()
{
    printf("= Menu: ============================\n");
    printf("(1) Choose Two Number From The List\n");
    printf("(2) Addition\n");
    printf("(3) Subtraction\n");
    printf("(4) Multiplication\n");
    printf("(5) Division\n");
    printf("(6) Exit & Print Output As A File\n");
}

List *read_file(FILE *file, int number_of_lists)
{
    if (file == NULL)
        printf("Failed To Open This File :(\n\n");

    else if (file != NULL)
    {
        if (number_of_lists <= 0)
        {
            printf("* File Is Empty !\n\n");
            exit(0);
        }
        else if (number_of_lists < 2)
        {
            printf("* The file must contain at (least TWO) numbers to perform operations\n\n");
            exit(0);
        }
        printf("The File Was Read Successfully :)\n\n");
        printf("List Of Numbers [ %d ]:\n", number_of_lists);
    }

    List *listOfNumbers = (List *)malloc(sizeof(struct node) * number_of_lists);
    if (listOfNumbers == NULL)
    {
        printf("Memory allocation failed :(\n\n");
        exit(1);
    }

    List list = make_empty(NULL);
    int c;
    for (int i = 0; i < number_of_lists; i++)
    {
        c = getc(file);

        if (c == '-')
        {
            list->Data = -1;
            c = getc(file);
        }
        else if (isDigit(c))
        {
            list->Data = 1;
            insert_end(char_to_int(c), list);
            c = getc(file);
        }

        while (isDigit(c) && c != EOF)
        {
            insert_end(char_to_int(c), list);
            c = getc(file);
        }

        remove_zeros(list);
        listOfNumbers[i] = copy_list(list);
        delete_list(list);
    }

    fclose(file);

    return listOfNumbers;
}

int isDigit(int ch) // To read numbers only
{
    return (ch >= '0' && ch <= '9');
}

List get_number_by_index(List *numbers, int index)
{
    return numbers[index - 1];
}

void print_numbers(List *listOfNumbers, int number_of_lists) // To Print All Number
{
    for (int i = 0; i < number_of_lists; i++)
    {
        printf("%d) ", i + 1);
        print_list(listOfNumbers[i]);
    }
    printf("\n");
}

List ReverseList(List list)
{
    if (list == NULL || list->Next == NULL)
        return list;

    List prev = NULL;
    List current = list->Next;
    List next = NULL;

    while (current != NULL)
    {
        next = current->Next;
        current->Next = prev;
        prev = current;
        current = next;
    }

    list->Next = prev;

    return list;
}

void fprint_list(List L, FILE *file)
{
    Position current_node;

    if (isNegative(L))
        fprintf(file, "-");

    current_node = L->Next->Next;

    while (current_node != NULL)
    {
        fprintf(file, "%d", current_node->Data);
        current_node = current_node->Next;
    }
}

void fprint_result(List L, FILE *file)
{
    Position current_node;

    if (isNegative(L))
        fprintf(file, "-");

    current_node = L->Next;

    while (current_node != NULL)
    {
        fprintf(file, "%d", current_node->Data);
        current_node = current_node->Next;
    }
    fprintf(file, "\n");
}

void handle_output_file(List num1, List num2, int OP, FILE *file)
{
    if (OP == ADDITION)
    {
        fprint_list(num1, file);
        fprintf(file, " + ");
        fprint_list(num2, file);
        fprintf(file, " = ");

        if (isZero(num1) || isZero(num2))
        {
            if ((isZero(num1) && isNegative(num2)) || (isZero(num2) && isNegative(num1)))
            {
                fprintf(file, "-");
                fprint_result(add(absolute_value(num1), absolute_value(num2)), file);
            }
            else
                fprint_result(add(absolute_value(num1), absolute_value(num2)), file);
        }

        else if (!isNegative(num1) && !isNegative(num2))
        {
            if ((equal(absolute_value(num1), absolute_value(num2))) || (isGreaterThan(absolute_value(num1), absolute_value(num2))))
                fprint_result(add(absolute_value(num1), absolute_value(num2)), file);

            else if (isGreaterThan(absolute_value(num2), absolute_value(num1)))
                fprint_result(add(absolute_value(num2), absolute_value(num1)), file);
        }

        else if (isNegative(num1) && isNegative(num2))
        {
            fprintf(file, "-");
            if ((equal(absolute_value(num1), absolute_value(num2))) || ((isGreaterThan(absolute_value(num1), absolute_value(num2)))))
                fprint_result(add(absolute_value(num1), absolute_value(num2)), file);

            else if (isGreaterThan(num2, num1))
                fprint_result(add(absolute_value(num2), absolute_value(num1)), file);
        }

        else if ((isNegative(num1) && !isNegative(num2)) || (!isNegative(num1) && isNegative(num2)))
        {
            if (equal(absolute_value(num1), absolute_value(num2)))
                fprintf(file, "0\n");

            else if ((isGreaterThan(absolute_value(num1), absolute_value(num2)) && isNegative(num1)))
            {
                fprintf(file, "-");
                fprint_result(subtract(absolute_value(num1), absolute_value(num2)), file);
            }
            else if ((isGreaterThan(absolute_value(num2), absolute_value(num1)) && isNegative(num2)))
            {
                fprintf(file, "-");
                fprint_result(subtract(absolute_value(num2), absolute_value(num1)), file);
            }
            else
                fprint_result(subtract(absolute_value(num2), absolute_value(num1)), file);
        }
    }

    else if (OP == SUBTRACTION)
    {
        fprint_list(num1, file);
        fprintf(file, " - ");
        fprint_list(num2, file);
        fprintf(file, " = ");

        if (isZero(num1) || isZero(num2))
        {
            if (isZero(num1) && !isNegative(num2) || isZero(num2) && isNegative(num1))
            {
                fprintf(file, "-");
                fprint_result(add(absolute_value(num1), absolute_value(num2)), file);
            }
            else if (isZero(absolute_value(num1)) && isNegative(num2))
                fprint_result(add(absolute_value(num1), absolute_value(num2)), file);
            else
                fprint_result(add(absolute_value(num1), absolute_value(num2)), file);
        }

        else if (!isNegative(num1) && !isNegative(num2))
        {
            if (equal(absolute_value(num1), absolute_value(num2)))
                fprintf(file, "0\n");

            else if (isGreaterThan(num1, num2))
                fprint_result(subtract(absolute_value(num1), absolute_value(num2)), file);

            else if (isGreaterThan(num2, num1))
            {
                fprintf(file, "-");
                fprint_result(subtract(absolute_value(num2), absolute_value(num1)), file);
            }
        }

        else if (isNegative(num1) && isNegative(num2))
        {
            if (equal(absolute_value(num1), absolute_value(num2)))
                fprintf(file, "0\n");

            else if (isGreaterThan(absolute_value(num1), absolute_value(num2)))
            {
                fprintf(file, "-");
                fprint_result(subtract(absolute_value(num1), absolute_value(num2)), file);
            }
            else if (isGreaterThan(absolute_value(num2), absolute_value(num1)))
                fprint_result(subtract(absolute_value(num2), absolute_value(num1)), file);
        }

        else
        {
            if (((equal(absolute_value(num1), absolute_value(num2))) && (isNegative(num2))))
                fprint_result(add(absolute_value(num1), absolute_value(num2)), file);

            else if (((equal(absolute_value(num1), absolute_value(num2))) && (isNegative(num1))))
            {
                fprintf(file, "-");
                fprint_result(add(absolute_value(num1), absolute_value(num2)), file);
            }

            else if (isGreaterThan(num1, num2))
                fprint_result(add(absolute_value(num1), absolute_value(num2)), file);

            else if (isGreaterThan(num2, num1))
            {
                fprintf(file, "-");
                fprint_result(add(absolute_value(num2), absolute_value(num1)), file);
            }
        }
    }

    else if (OP == MULTIPLICATION)
    {
        fprint_list(num1, file);
        fprintf(file, " * ");
        fprint_list(num2, file);
        fprintf(file, " = ");

        if (isZero(num1) || isZero(num2))
            fprintf(file, "0\n");

        else if ((!isNegative(num1) && !isNegative(num2)) || (isNegative(num1) && isNegative(num2)))
            fprint_result(multiply(absolute_value(num1), absolute_value(num2)), file);

        else
        {
            fprintf(file, "-");
            fprint_result(multiply(absolute_value(num1), absolute_value(num2)), file);
        }
    }

    else if (OP == DIVISION)
    {
        fprint_list(num1, file);
        fprintf(file, " / ");
        fprint_list(num2, file);
        fprintf(file, " = ");

        if (isZero(num2) && (isNegative(num1) || !isNegative(num1)))
            fprintf(file, "Error: Division by zero !\n");
        else if (isZero(num1) && (isNegative(num2) || !isNegative(num2)))
            fprintf(file, "0\n");
        else if (equal(absolute_value(num1), absolute_value(num2)) && ((!isNegative(num1) && !isNegative(num2)) || (isNegative(num1) && isNegative(num2))))
            fprintf(file, "1\n");
        else if (equal(absolute_value(num1), absolute_value(num2)) && ((isNegative(num1) && !isNegative(num2)) || (!isNegative(num1) && isNegative(num2))))
            fprintf(file, "-1\n");
        else if ((!isNegative(num1) && !isNegative(num2)) || (isNegative(num1) && isNegative(num2)))
            divide(num1, num2);
        else
        {
            fprintf(file, "-");
            divide(num1, num2);
        }
    }
}

int successive_subtraction(List num1_List, List num2_List)
{
    if (equal(num1_List, num2_List))
        return 1;

    List num1_List_copy = ReverseList(ReverseList(num1_List));
    List num2_List_copy = ReverseList(ReverseList(num2_List));

    List sub = subtract(num1_List_copy, absolute_value(num2_List_copy));
    // Calculate the digit of the quotient
    int quotient;
    for (quotient = 1; isGreaterThan(sub, absolute_value(num2_List_copy)) || equal(sub, absolute_value(num2_List_copy)); quotient++)
        sub = subtract(sub, absolute_value(num2_List_copy));
    return quotient;
}