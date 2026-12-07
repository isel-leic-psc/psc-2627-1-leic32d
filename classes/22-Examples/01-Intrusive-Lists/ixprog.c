#include <stdio.h>
#include "ixlist.h"

typedef struct {
    int value;
    ixnode node;
} integer;

typedef struct {
    const char * name;
	short _unused;
    ixnode node;
    int number;
} student;

int main() {
	ixlist integers, students;
	
	ixlist_init(&integers);
	ixlist_init(&students);

    // Integer nodes
    integer i1 = { .value = 10 };
    integer i2 = { .value = 20 };
    integer i3 = { .value = 30 };
    integer i4 = { .value = 40 };

	ixlist_addLast(&integers, &(i2.node));
	ixlist_addFirst(&integers, &(i1.node));
	ixlist_addLast(&integers, &(i4.node));
	ixlist_insertBefore(&(i4.node), &(i3.node));

    printf("Integers:\n");
    for (ixnode * p = integers.next; p != &integers; p = p->next) {
		integer * i =
			containerof(p,integer,node);
		printf("%d\n", i->value);
	}

    // Student nodes
    student s1 = { .number = 32145, .name = "Joe Smith" };
    student s2 = { .number = 38762, .name = "John Doe" };
    student s3 = { .number = 41238, .name = "Mary Jane" };
    student s4 = { .number = 47891, .name = "Alice Brown" };
    student s5 = { .number = 49526, .name = "Bob Miller" };

    ixlist_addLast(&students, &s1.node);
    ixlist_addLast(&students, &s2.node);
    ixlist_addLast(&students, &s3.node);
    ixlist_addLast(&students, &s4.node);
    ixlist_insertAfter(&s4.node, &s5.node);

    ixlist_remove(&s2.node);

    printf("\nStudents:\n");
    for (ixnode * p = students.next; p != &students; p = p->next) {
        student * s =
			containerof(p, student, node);
        printf("%d: %s\n", s->number, s->name);
    }

    // Empty the integer list
    while (!ixlist_isEmpty(&integers)) {
        ixlist_remove(integers.next);
	}

	puts("");
	printf("Integers empty? %s\n",
	       ixlist_isEmpty(&integers) ? "yes" : "no");

	printf("Students empty? %s\n", 
	       ixlist_isEmpty(&students) ? "yes" : "no");

	return 0;
}








