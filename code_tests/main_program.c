#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <linux/kernel.h>
#include <sys/syscall.h>
#include "421queue.h"

#define INIT_SYSCALL 600
#define FREE_SYSCALL 601
#define DEQUEUE_SYSCALL 602
#define ENQUEUE_SYSCALL 603

long init_queue() {
        return syscall(INIT_SYSCALL);
}
long free_queue() {
        return syscall(FREE_SYSCALL);
}
long dequeue_queue(qnode_421_t* dest) {
        return syscall(DEQUEUE_SYSCALL, dest);
}
long enqueue_queue(qnode_421_t* node) {
        return syscall(ENQUEUE_SYSCALL, node);
}

void main(int argc, char** argv){
	// Initialize queue
	printf("Initializing queue...\n");
	init_queue();	

	// Enqueue nodes
	printf("Enqueuing nodes...\n");
	qnode_421_t** nodes = (void *)malloc(sizeof(qnode_421_t*) * 5);
	for (int i = 0; i < 5; i++){
		nodes[i] = (void *)malloc(sizeof(qnode_421_t));
		nodes[i]->id = i;
	}
	enqueue_queue(nodes[0]);
	printf("\tNode: %d\n", nodes[0]->id);
	enqueue_queue(nodes[1]);
	printf("\tNode: %d\n", nodes[1]->id);
	enqueue_queue(nodes[2]);
	printf("\tNode: %d\n", nodes[2]->id);
	enqueue_queue(nodes[3]);
	printf("\tNode: %d\n", nodes[3]->id);
	enqueue_queue(nodes[4]);
	printf("\tNode: %d\n", nodes[4]->id);

	// Dequeue nodes
	printf("Dequeuing nodes...\n");
	for (int i = 0; i < 5; i++){
		qnode_421_t* node = malloc(sizeof(qnode_421_t));
		dequeue_queue(node);
		printf("\tNode: %d\n", node->id);
		free(node);
	}

	// Deallocate queue
	printf("Deallocating queue...\n");
	free_queue();	

	free(nodes);

	printf("Done\n");

	// Exit with success
	exit(0);
}

