#include "hash_tables.h"

/**
 * key_index - Gets the array index of a key
 * @key: Key string
 * @size: Number of slots in the hash table
 *
 * Return: Index at which the key should be stored
 */
unsigned long int key_index(const unsigned char *key, unsigned long int size)
{
	return (hash_djb2(key) % size);
}
