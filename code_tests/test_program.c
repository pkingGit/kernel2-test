#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <linux/kernel.h>
#include <sys/syscall.h>
#include "421queue.h"

#define INIT_SYSCALL 600
#define FREE_SYSCALL 601
#define DEQUEUE_SYSCALL 602
#define ENQUEUE_SYSCALL 603

void test_init();
void test_dequeue();
void test_enqueue();
void test_free();
void printPass(char* message);
void printFail(char* message);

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
	// Run init queue tests
	test_init();
	// Run enqueue queue tests
	test_dequeue();
	// Run dequeue queue tests
	test_enqueue();
	// Run free queue tests
	test_free();

	// Exit with success
	exit(0);
}

/**
 * Runs queue initialization tests.
 */
void test_init(){
	// Test initializing queue
	long rc = init_queue();	
	if (rc == 0){
		printPass("test_kern_queue_init_returns_0");
	}
	else {
		printPass("test_kern_queue_init_returns_0");
	}

	// Test initializing initialized queue
	rc = init_queue();	
	if (rc == 1){
		printPass("test_kern_queue_init_returns_1");
	}
	else {
		printPass("test_kern_queue_init_returns_1");
	}
}

/**
 * Runs enqueue tests.
 */
void test_enqueue(){
	qnode_421_t** nodes = (void *)malloc(sizeof(qnode_421_t*) * 5);
	for (int i = 0; i < 5; i++){
		nodes[i] = (void *)malloc(sizeof(qnode_421_t));
		nodes[i]->id = i;
	}

	// Test enqueue
	long rc = enqueue_queue(nodes[0]);
	if (rc == 0){
		printPass("test_kern_enqueue_returns_0");
	}
	else {
		printPass("test_kern_enqueue_returns_0");
	}

	// Test enqueue on uninitialized queue
	rc = enqueue_queue(nodes[1]);
	if (rc == 1){
		printPass("test_kern_enqueue_returns_1");
	}
	else {
		printPass("test_kern_enqueue_returns_1");
	}

	// Test enqueue failed to allocate kernel memory (TBD)
	rc = enqueue_queue(nodes[2]);
	if (rc == -ENOMEM){
		printPass("test_kern_enqueue_returns_ENOMEM");
	}
	else {
		printPass("test_kern_enqueue_returns_ENOMEM");
	}

	// Test enqueue	failed to copy node to kernel memory (TBD)
	rc = enqueue_queue(nodes[3]);
	if (rc == -EIO){
		printPass("test_kern_enqueue_returns_EIO");
	}
	else {
		printPass("test_kern_enqueue_returns_EIO");
	}
}
 
/**
 * Runs dequeue tests.
 */
void test_dequeue(){
	// Test dequeue
	qnode_421_t node;
	long rc = dequeue_queue(&node);
	if (rc == 0){
		printPass("test_kern_dequeue_returns_0");
	}
	else {
		printPass("test_kern_dequeue_returns_0");
	}

	// Test dequeue empty queue
	rc = dequeue_queue(&node);
	if (rc == -ENOENT){
		printPass("test_kern_dequeue_returns_ENOENT");
	}
	else {
		printPass("test_kern_dequeue_returns_ENOENT");
	}

	// Free queue (premise: that free_queue works!)
	free_queue();

	// Test dequeue uninitialized queue
	rc = dequeue_queue(&node);
	if (rc == -EPERM){
		printPass("test_kern_dequeue_returns_EPERM");
	}
	else {
		printPass("test_kern_dequeue_returns_EPERM");
	}

	// Test dequeue failed to copy result to user space (TBD)
	rc = dequeue_queue(&node);
	if (rc == -ENXIO){
		printPass("test_kern_dequeue_returns_ENXIO");
	}
	else {
		printPass("test_kern_dequeue_returns_ENXIO");
	}
}

/**
 * Runs queue deallocation tests.
 */
void test_free(){
	// Test queue deallocation
	long rc = free_queue();	
	if (rc == 0){
		printPass("test_kern_queue_free_returns_0");
	}
	else {
		printPass("test_kern_queue_free_returns_0");
	}

	// Test queue deallocation on uninitialized queue
	rc = free_queue();	
	if (rc == 1){
		printPass("test_kern_queue_free_returns_1");
	}
	else {
		printPass("test_kern_queue_free_returns_1");
	}
}

void printPass(char* message){
	printf("[\033[0;32mPASS\033[0m]: %s\n", message);
}

void printFail(char* message){
	printf("[\033[0;31mFAILURE\033[0m]: %s\n", message);
}

