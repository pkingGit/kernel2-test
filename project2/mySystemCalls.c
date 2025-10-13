#include <linux/kernel.h>
#include <linux/syscalls.h>
#include <linux/slab.h>
#include <linux/uaccess.h>
#include <linux/errno.h>
#include "421queue.h"

kqueue_421_t* queue = NULL;


qnode_421_t* get_head_node(void) {
	// If queue not initialized
	if (queue == NULL){
		// Print error and return NULL
		printk("ERROR: queue not initialized");
		return NULL;
	}
	// Return head of queue
	return queue->head;
}

qnode_421_t* get_tail_node(void) {
	// If queue not initialized
	if (queue == NULL){
		// Print error and return NULL
		printk("ERROR: queue not initialized");
		return NULL;
	}
	// Return tail of queue
	return queue->tail;
}

qnode_421_t* dequeue(void) {
	qnode_421_t* result;
	// If queue not initialized
	if (queue == NULL){
		// Print error and return NULL
		printk("ERROR: queue not initialized");
		return (void *)-EPERM;
	}
	// Get head node as result
	result = queue->head;
	// If queue has head
	if (queue->head != NULL){
		// If head is also tail (only 1 node)
		if (queue->head == queue->tail){
			// Remove queue head and tail
			queue->head = queue->tail = NULL;
		}
		else {
			// Assign next node as queue head
			queue->head = queue->head->next;
		}
		// Decrement queue node count
		queue->num_nodes--;
	}
	else {
		// Print error message and return failure
		printk("ERROR: queue is empty");
		return (void *)-ENOENT;
	}
	// Return former queue tail
	return result;
}

void enqueue(qnode_421_t* node) {
	// If queue not initialized
	if (queue == NULL){
		// Print error and return
		printk("ERROR: queue not initialized");
		return;
	}
	// If no nodes in queue
	if (queue->head == NULL){
		// Assign node as queue head and tail
		queue->tail = queue->head = node;
	}
	else{
		// Point previous queue tail to new node
		queue->tail->next = node;
		// Assign node as queue tail
		queue->tail = node;
	}
	// Increment queue node count
	queue->num_nodes++;
}

long queue_init(void) {
	// If queue exists
	if (queue != NULL){
		// Deallocate queue
		queue_free();
	}
	// Allocate queue
	if ((queue = kmalloc(sizeof(kqueue_421_t), GFP_KERNEL)) == NULL){
		// Print error message and return failure
		printk("ERROR: failed to initialize queue");
		return 1;
	}
	// Initialize queue properties
	queue->head = NULL;
	queue->tail = NULL;
	queue->num_nodes = 0;
	// Return success
	return 0;
}

long queue_free(void) {
	qnode_421_t* node;
	// If queue not initialized
	if (queue == NULL){
		// Print error and return failure
		printk("ERROR: queue not initialized");
		return 1;
	}
	// Deallocate all nodes in queue
	while (queue->head != NULL){
		// Save pointer to next node
		node = queue->head->next;
		// Deallocate queue head
		kfree(queue->head);
		// Assign next node as queue head
		queue->head = node;
	}
	// Reset remaining queue properties
	queue->tail = NULL;
	queue->num_nodes = 0;
	// Deallocate queue
	kfree(queue);
	queue = NULL;
	// Return success
	return 0;
}

void restore_dequeued_result(qnode_421_t* node){
	// Restore result
	node->next = queue->head;
	queue->head = node;
	if (queue->tail == NULL){
		queue->tail = queue->head;
	}
}

// kernel-space initializer.
SYSCALL_DEFINE0(kern_queue_init) {
	// Call queue init function
	return queue_init();
}

// kernel-space free-er.
SYSCALL_DEFINE0(kern_queue_free) {
	// Call queue free function
	return queue_free();
}

/**
 * kernel-space function to dequeue a Node.
 * HINT:  remember, your user-space program will need the value of the node.
 *        how can you get the data from kernel-space to user-space, i wonder?
 * RETURN VALUE: should be 0 on success, 1 otherwise.
 */
SYSCALL_DEFINE1(kern_dequeue, void __user*, dest) {
	// Call dequeue function
	qnode_421_t* result = dequeue();
	// If error returns
	if ((long)result == -EPERM || (long)result == -ENOENT){
		return (long)result;
	}
	// If result returned
	if (result != NULL){
		// If copy to user space failed
		if (copy_to_user(dest, result, sizeof(qnode_421_t)) != 0){
			// Restore result
			restore_dequeued_result(result);
			// Print error message and return failure
			printk("ERROR: failed to copy result to user space");
			return -ENXIO;
		}
		// Deallocate kernel space for result
		kfree(result);
	}
	// Return success
	return 0;
}

/**
 * kernel-space function to enqueue a node.
 * HINT:  you will have to get the data from user-space into kernel space.
 *        how can you do that?
 * RETURN VALUE: should be 0 on success, 1 otherwise.
 */
SYSCALL_DEFINE1(kern_enqueue, void __user*, node) {
	qnode_421_t* knode = NULL;
	// If node given
	if (node != NULL){
		// Copy node from user space to kernel space
		knode = kmalloc(sizeof(qnode_421_t), GFP_KERNEL);
		// If allocation failed
		if (knode == NULL){
			// Print error message and return failure
			printk("ERROR: failed to allocate kernel space for node");
			return -ENOMEM;
		}
		if (copy_from_user(knode, node, sizeof(qnode_421_t)) != 0){
			// Print error message and return failure
			printk("ERROR: failed to copy node to kernel space");
			return -EIO;
		}
	}
	// Call enqueue function and return
	enqueue(knode);

	// Return success
	return 0;
}
