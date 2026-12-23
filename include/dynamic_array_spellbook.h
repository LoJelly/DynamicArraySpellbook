#ifndef DYNAMIC_ARRAY_SPELLBOOK_H
#define DYNAMIC_ARRAY_SPELLBOOK_H

#include <stdlib.h>
#include <string.h>

/**
  Dynamic array holding integers.
*/
typedef struct dynas_int_arr
{
	int *data;
	size_t size;
	size_t capacity;
	bool alloc_failure;
} dynas_int_arr;
/**
  Dynamic array holding floats.
*/
typedef struct dynas_float_arr
{
	float *data;
	size_t size;
	size_t capacity;
	bool alloc_failure;
} dynas_float_arr;
/**
  Dynamic array holding doubles.
*/
typedef struct dynas_double_arr
{
	double *data;
	size_t size;
	size_t capacity;
	bool alloc_failure;
} dynas_double_arr;
/**
  Dynamic array holding characters.

  This dynamic array is special,
  as it can represent a string.
*/
typedef struct dynas_char_arr
{
	char *data;
	size_t size;
	size_t capacity;
	bool alloc_failure;
} dynas_char_arr;
/**
  Dynamic array holding strings.
*/
typedef struct dynas_string_arr
{
	char **data;
	size_t size;
	size_t capacity;
	bool alloc_failure;
} dynas_string_arr;
/**
  Dynamic array holding generic pointers.
*/
typedef struct dynas_void_arr
{
	void **data;
	size_t size;
	size_t capacity;
	bool alloc_failure;
} dynas_void_arr;

/**
  Initializes the given dynamic array.

  @note This macro expects a pointer to the dynamic array.

  The given dynamic array must have at least
  3 fields:

  - A pointer representing the array, called 'data.'
  - A size_t called 'size.' This is the array's current size in bytes.
  - A size_t called 'capacity.' This is the max size of the array in bytes.
  - A bool called 'alloc_failure.' This determines when the array
	has failed to allocate memory.

  When a dynamic array is initialized, its size is 0, its capacity
  starts out at 10, and its data is automatically allocated for you.

  @important Make sure you call dynas_free(&dynamic_array) when you are
  ready to free the dynamic array's memory.
*/
#define dynas_init(dynamic_array) \
	do { \
		(dynamic_array)->size = 0; \
		(dynamic_array)->capacity = 10; \
		(dynamic_array)->data = calloc((dynamic_array)->capacity, sizeof(*(dynamic_array)->data)); \
		if(!(dynamic_array)->data) \
		{ \
			(dynamic_array)->alloc_failure = true; \
			(dynamic_array)->data = NULL; \
			(dynamic_array)->capacity = 0; \
			break; \
		} \
		(dynamic_array)->alloc_failure = false; \
	} while(0)

/**
  Frees a dynamic array's data.

  @note This macro expects a pointer to the dynamic array.

  If the array is holding strings, use dynas_free_strarr(...)
  instead.
*/
#define dynas_free(dynamic_array) \
	do { \
		(dynamic_array)->size = 0; \
		(dynamic_array)->capacity = 0; \
		free((dynamic_array)->data); \
		(dynamic_array)->data = NULL; \
		(dynamic_array)->alloc_failure = false; \
	} while(0)

/**
  Frees a dynamic array's data.

  @note This macro is targeted towards dynamic
  arrays that hold strings.
*/
#define dynas_free_strarr(dynamic_array) \
	do { \
		for(size_t i = 0; i < (dynamic_array)->size; ++i) \
			free((dynamic_array)->data[i]); \
		(dynamic_array)->size = 0; \
		(dynamic_array)->capacity = 0; \
		free((dynamic_array)->data); \
		(dynamic_array)->data = NULL; \
		(dynamic_array)->alloc_failure = false; \
	} while(0)

/**
  Obtains an item at a given index in a dynamic array.

  @note This macro expects a pointer to the dynamic array.

  Make sure the index is valid before
  calling this macro, as it does not validate the index.
*/
#define dynas_get(dynamic_array, idx) *((dynamic_array)->data + (idx))

/**
  This macro determines if the given dynamic array needs
  to expand, and it will automatically expand the
  array if necessary.

  @note This macro expects a pointer to the dynamic array.
*/
#define dynas_expand(dynamic_array) \
	do { \
		if(!(dynamic_array)->alloc_failure && (dynamic_array)->size >= (dynamic_array)->capacity) \
		{ \
			if((dynamic_array)->capacity <= SIZE_MAX / 2) \
			{ \
				size_t new_cap = (dynamic_array)->capacity ? (dynamic_array)->capacity * 2 : 10; \
				if(new_cap > SIZE_MAX / sizeof(*(dynamic_array)->data)) \
				{ \
					(dynamic_array)->alloc_failure = true; \
					break; \
				} \
				__typeof__((dynamic_array)->data) ptr = realloc((dynamic_array)->data, new_cap * sizeof(*(dynamic_array)->data)); \
				if(ptr) \
				{ \
					(dynamic_array)->capacity = new_cap; \
					(dynamic_array)->data = ptr; \
				} \
				else \
					(dynamic_array)->alloc_failure = true; \
			} \
			else \
				(dynamic_array)->alloc_failure = true; \
		} \
	} while(0)

/**
  This macro determines if the given dynamic array
  needs to expand based on a minimum size.

  @note This macro expects a pointer to the dynamic array.
*/
#define dynas_ensure_size(dynamic_array, min_size) \
	do { \
		if((dynamic_array)->capacity >= (min_size)) \
			break; \
		__typeof__((dynamic_array)->data) ptr = realloc((dynamic_array)->data, min_size); \
		if(ptr) \
		{ \
			(dynamic_array)->capacity = min_size; \
			(dynamic_array)->data = ptr; \
		} \
		else \
			(dynamic_array)->alloc_failure = true; \
	} while(0)

/**
  Adds an item to a dynamic array.

  @note This macro expects a pointer to the dynamic array.

  @note The dynamic array will auto-expand if necessary.

  If using a string array, use dynas_add_strarr(...).
*/
#define dynas_add(dynamic_array, item) \
	do { \
		dynas_expand(dynamic_array); \
		if((dynamic_array)->alloc_failure) \
			break; \
		(dynamic_array)->data[(dynamic_array)->size] = (item); \
		(dynamic_array)->size++; \
	} while(0)

/**
  Adds multiple characters to a char array (string).

  @note This macro expects a pointer to a dynas_char_arr
  or a similar string-like structure.

  @note The dynamic array will auto-expand if necessary.

  @see dynas_char_arr
*/
#define dynas_add_chars(dynamic_array, str) \
	do { \
		size_t str_len = strlen((str)); \
		dynas_ensure_size(dynamic_array, str_len + 1); \
		if((dynamic_array)->alloc_failure) \
			break; \
		for(size_t i = 0; i < str_len; ++i) \
		{ \
			(dynamic_array)->data[(dyanmic_array)->size] = *((str) + i); \
			(dynamic_array)->size++; \
		} \
	} while(0)

/**
  Adds a string to a dynamic array.

  @note This macro expects a pointer to the dynamic array.
*/
#define dynas_add_strarr(dynamic_array, str) \
	do { \
		dynas_expand(dynamic_array); \
		if((dynamic_array)->alloc_failure) \
			break; \
		char *s = strdup((str)); \
		if(!s) \
		{ \
			(dynamic_array)->alloc_failure = true; \
			break; \
		} \
		(dynamic_array)->data[(dynamic_array)->size] = s; \
		(dynamic_array)->size++; \
	} while(0)

/**
  Inserts an item into a dynamic array at a given index.
  After insertion, the item will be at the exact index given.

  @note This macro expects a pointer to the dynamic array.

  @note You can use this macro to append a value
  to the array if the given index is equal
  to the size of the array. However, if the
  index is invalid (greater than the size
  of the array), then this macro will
  result in undefined behavior.

  @important The order of arguments should be:
  dynamic_array, index, item.

  For string arrays, use dynas_insert_strarr(...).
*/
#define dynas_insert(dynamic_array, idx, item) \
	do { \
		dynas_expand(dynamic_array); \
		if((dynamic_array)->alloc_failure) \
			break; \
		memmove((dynamic_array)->data + (idx) + 1, (dynamic_array)->data + (idx), ((dynamic_array)->size - (idx)) * sizeof(*(dynamic_array)->data)); \
		(dynamic_array)->data[(idx)] = (item); \
		(dynamic_array)->size++; \
	} while(0)

/**
  Inserts a string into a dynamic array at a given index.
  After insertions, the string will be at the exact index given.

  @note This macro expects a pointer to the dynamic array.

  @see dynas_insert(dynamic_array, idx, item)
*/
#define dynas_insert_strarr(dynamic_array, idx, str) \
	do { \
		dynas_expand(dynamic_array); \
		if((dynamic_array)->alloc_failure) \
			break; \
		memmove((dynamic_array)->data + (idx) + 1, (dynamic_array)->data + (idx), ((dynamic_array)->size - (idx)) * sizeof(*(dynamic_array)->data)); \
		char *s = strdup(str); \
		if(!s) \
		{ \
			(dynamic_array)->alloc_failure = true; \
			break; \
		} \
		(dynamic_array)->data[(idx)] = s; \
		(dynamic_array)->size++; \
	} while(0)

/**
  Sets a specific item at a specific index in a dynamic array.

  @note This macro expects a pointer to the dynamic array.

  @note This macro does not validate the size of the array
  or the index given, so make sure the index is
  valid for the given array, otherwise undefined
  behavior may occur.

  @important The order of arguments should be:
  dynamic_array, index, item.
*/
#define dynas_set(dynamic_array, idx, item) \
	do { \
		(dynamic_array)->data[(idx)] = (item); \
	} while(0)

/**
  Sets a specific string at a specific index in a dynamic array.

  @note This macro expects a pointer to the dynamic array.

  @see dynas_set(dynamic_array, idx, item)
*/
#define dynas_set_strarr(dynamic_array, idx, str) \
	do { \
		dynas_remove_strarr(dynamic_array, str); \
		char *s = strdup(str); \
		if(!s) \
		{ \
			(dynamic_array)->alloc_failure = true; \
			break; \
		} \
		(dynamic_array)->data[(idx)] = s; \
	} while(0)

/**
  Replaces a specific item at a specific index in a dynamic array.

  @note This macro expects a pointer to the dynamic array.

  @note This macro does not validate the size of the
  array or the index given, so make sure the index
  is valid for the given array, otherwise
  undefined behavior may occur.
*/
#define dynas_replace_at(dynamic_array, idx, item) \
	do { \
		dynas_remove_at(dynamic_array, idx); \
		dynas_insert(dynamic_array, idx, item); \
	} while(0)

/**
  Replaces a specific string at a specific index in a dynamic array.

  @note This macro expects a pointer to the dynamic array.

  @see dynas_replace_at(dynamic_array, idx, item)
*/
#define dynas_replace_at_strarr(dynamic_array, idx, str) \
	do { \
		dynas_remove_at_strarr(dynamic_array, idx); \
		dynas_insert_strarr(dynamic_array, idx, str); \
	} while(0)

/**
  Replaces a specific item in a dynamic array
  based on equality.

  @note This macro expects a pointer to the dynamic array.

  @note This macro will search for a matching value in the
  array, and will replace the item with the replace value
  if it's found. Due to this, this macro will only ever
  replace the first occurrence of the given value. The 3rd
  argument should be a signed integer value indicating whether
  or not the item was found in the array and replaced.
  If 'result' is -1, the item was not found, and therefore
  not replaced. If 'result' is not -1, it will be equal
  to the index the item was found at.
*/
#define dynas_replace_item_result(dynamic_array, target_item, new_item, result) \
	do { \
		int dynas_item_idx = -1; \
		dynas_find_item(dynamic_array, target_item, dynas_item_idx); \
		if(dynas_item_idx != -1) \
		{ \
			dynas_replace_at(dynamic_array, dynas_item_idx, new_item); \
		} \
		(result) = dynas_item_idx; \
	} while(0)

/**
  Replaces a specific string in a dynamic array
  based on equality.

  @note This macro expects a pointer to the dynamic array.

  @note This macro will search for a matching string in the
  array, and will replace the string with the replace string
  if it's found. Due to this, this macro will only ever
  replace the first occurrence of the given string. The 3rd
  argument should be a signed integer value indicating whether
  or not the string was found in the array and replaced.
  If 'result' is -1, the string was not found, and therefore
  not replaced. If 'result' is not -1, it will be equal
  to the index the string was found at.
*/
#define dynas_replace_strarr_result(dynamic_array, target_str, new_str, result) \
	do { \
		int dynas_item_idx = -1; \
		dynas_find_strarr(dynamic_array, target_str, dynas_item_idx); \
		if(dynas_item_idx != -1) \
		{ \
			dynas_replace_at_strarr(dynamic_array, dynas_item_idx, new_str); \
		} \
		(result) = dynas_item_idx; \
	} while(0)

/**
  Replaces a specific item in a dynamic array
  based on equality.

  @note This macro expects a pointer to the dynamic array.

  @note This macro will search for a matching value in the
  array, and will replace the item with the replace value
  if it's found. Due to this, this macro will only ever
  replace the first occurrence of the given value.
*/
#define dynas_replace_item(dynamic_array, target_item, new_item) \
	do { \
		int dynas_item_idx = -1; \
		dynas_replace_item_result(dynamic_array, target_item, new_item, dynas_item_idx); \
	} while(0)

/**
  Replaces a specific string in a dynamic array
  based on equality.

  @note This macro expects a pointer to the dynamic array.

  @note This macro will search for a matching string in the
  array, and will replace the string with the replace string
  if it's found. Due to this, this macro will only ever
  replace the first occurrence of the given string.
*/
#define dynas_replace_strarr(dynamic_array, target_str, new_str) \
	do { \
		int dynas_item_idx = -1; \
		dynas_replace_strarr_result(dynamic_array, target_str, new_str, dynas_item_idx); \
	} while(0)

/**
  Removes an item from a dynamic array at a given index.

  @note This macro expects a pointer to the dynamic array.

  @note This macro does not validate the size of the
  array or the index given, so make sure the
  index is valid for the given array, otherwise
  undefined behavior may occur.
*/
#define dynas_remove_at(dynamic_array, idx) \
	do { \
		memmove((dynamic_array)->data + (idx), (dynamic_array)->data + (idx) + 1, ((dynamic_array)->size - (idx) - 1) * sizeof(*(dynamic_array)->data)); \
		(dynamic_array)->size--; \
	} while(0)

/**
  Removes a string from a dynamic array at a given index.

  @note This macro expects a pointer to the dynamic array.

  @see dynas_remove_at(dynamic_array, idx)
*/
#define dynas_remove_at_strarr(dynamic_array, idx) \
	do { \
		free(dynas_get(dynamic_array, idx)); \
		memmove((dynamic_array)->data + (idx), (dynamic_array)->data + (idx) + 1, ((dynamic_array)->size - (idx) - 1) * sizeof(*(dynamic_array)->data)); \
		(dynamic_array)->size--; \
	} while(0)

/**
  Removes an item from a dynamic array based
  on equality.

  @note This macro expects a pointer to the dynamic array.

  @note This macro will search for a matching
  value in the array, and will remove the item
  if it's found. Due to this, this macro
  will only ever remove the first occurrence
  of the given value. The 3rd argument
  should be a signed integer value indicating whether
  or not the item was found in the array and removed.
  If 'result' is -1, the item was not found, and therefore
  not removed. If 'result' is not -1, it will be equal
  to the index the item was found at before it was removed.
*/
#define dynas_remove_item_result(dynamic_array, item, result) \
	do { \
		int dynas_item_idx = -1; \
		dynas_find_item(dynamic_array, item, dynas_item_idx); \
		if(dynas_item_idx != -1) \
		{ \
			dynas_remove_at(dynamic_array, dynas_item_idx); \
		} \
		(result) = dynas_item_idx; \
	} while(0)

/**
  Removes a string from a dynamic array based
  on equality.

  @note This macro expects a pointer to the dynamic array.

  @note This macro will search for a matching
  string in the array, and will remove thestring 
  if it's found. Due to this, this macro
  will only ever remove the first occurrence
  of the given string. The 3rd argument
  should be a signed integer value indicating whether
  or not the string was found in the array and removed.
  If 'result' is -1, the string was not found, and therefore
  not removed. If 'result' is not -1, it will be equal
  to the index the string was found at before it was removed.
*/
#define dynas_remove_strarr_result(dynamic_array, str, result) \
	do { \
		int dynas_item_idx = -1; \
		dynas_find_strarr(dynamic_array, str, dynas_item_idx); \
		if(dynas_item_idx != -1) \
		{ \
			dynas_remove_at(dynamic_array, dynas_item_idx); \
		} \
		(result) = dynas_item_idx; \
	} while(0)

/**
  Removes an item from a dynamic array based
  on equality.

  @note This macro expects a pointer to the dynamic array.

  @note This macro will search for a matching
  value in the array, and will remove the item
  if it's found. Due to this, this macro
  will only ever remove the first occurrence
  of the given value. To see whether or not the
  item was removed, use dynas_remove_item_result(...).
*/
#define dynas_remove_item(dynamic_array, item) \
	do { \
		int dynas_item_dx = -1; \
		dynas_remove_item_result(dynamic_array, item, dynas_item_idx); \
	} while(0)

/**
  Removes a string from a dynamic array based
  on equality.

  @note This macro expects a pointer to the dynamic array.

  @note This macro will search for a matching
  string in the array, and will remove the string
  if it's found. Due to this, this macro
  will only ever remove the first occurrence
  of the given string. To see whether or not the
  string was removed, use dynas_remove_strarr_result(...).
*/
#define dynas_remove_strarr(dynamic_array, str) \
	do { \
		int dynas_item_dx = -1; \
		dynas_remove_strarr_result(dynamic_array, str, dynas_item_idx); \
	} while(0)

/**
  Determines if the given array contains a specific item.

  @note This macro expects a pointer to the dynamic array.

  @note The 3rd argument should be a signed integer value
  indicating whether or not the item was found in the array.
  If 'result' is -1, the item was not found. If 'result'
  is not -1, it is equal to the index the item was found at.
*/
#define dynas_find_item(dynamic_array, item, result) \
	do { \
		(result) = -1; \
		for(size_t i = 0; i < (dynamic_array)->size; ++i) \
		{ \
			if((dynamic_array)->data[i] == (item)) \
			{ \
				(result) = i; \
				break; \
			} \
		} \
	} while(0)

/**
  Determines if the given array contains a specific string.

  @note This macro expects a pointer to the dynamic array.

  @note The 3rd argument should be a signed integer value
  indicating whether or not the string was found in the array.
  If 'result' is -1, the string was not found. If 'result'
  is not -1, it is equal to the index the string was found at.
*/
#define dynas_find_strarr(dynamic_array, str, result) \
	do { \
		(result) = -1; \
		for(size_t i = 0; i < (dynamic_array)->size; ++i) \
		{ \
			if(strcmp(str, (dynamic_array)->data[i]) == 0) \
			{ \
				(result) = i; \
				break; \
			} \
		} \
	} while(0)

/**
  Clears the given dynamic array. Clearing the array
  results in its size being 0.

  @note This macro expects a pointer to the dynamic array.
*/
#define dynas_clear(dynamic_array) \
	do { \
		for(size_t i = 0; i < (dynamic_array)->size; ++i) \
		{ \
			(dynamic_array)->data[i] = 0; \
		} \
		(dynamic_array)->size = 0; \
	} while(0)

/**
  Clears the given dynamic array. Clearing the array results
  in its size being 0.

  @note This macro expects a pointer to the dynamic array.

  When using a string array, using dynas_clear_strarr(...)
  will also free the strings already stored in the array.
*/
#define dynas_clear_strarr(dynamic_array) \
	do { \
		for(size_t i = 0; i < (dynamic_array)->size; ++i) \
		{ \
			free((dynamic_array)->data[i]); \
			(dynamic_array)->data[i] = 0; \
		} \
		(dynamic_array)->size = 0; \
	} while(0)

/**
  Creates a new dynamic array based on a sub-region of
  another dynamic array.

  @note This macro expects a pointer to the target dynamic
  array, as well as the resulting dynamic array.

  @note 'start_idx' is inclusive, but 'end_idx' is exclusive.
  Additionally, 'start_idx' should always be less than 'end_idx' or
  undefined behavior may occur. To copy the full target array
  into the resulting array, 'start_idx' should be 0, and 'end_idx'
  should be the size of 'target_dynamic_array.'

  @note This macro does not validate the size of the
  array or the index given, so make sure the index
  is valid for the given array, otherwise undefined
  behavior may occur.

  @note This macro expects the resulting dynamic array to be
  initialized but empty.
*/
#define dynas_get_sub_arr(target_dynamic_array, start_idx, end_idx, result_dynamic_array) \
	do { \
		size_t dynas_ptr_range = (end_idx) - (start_idx); \
		size_t dynas_ptr_range_bytes = dynas_ptr_range * sizeof(*((target_dynamic_array)->data)); \
		memmove((result_dynamic_array)->data, (target_dynamic_array)->data + (start_idx), dynas_ptr_range_bytes); \
		(result_dynamic_array)->size += dynas_ptr_range; \
	} while(0)

/**
  Obtains the length of a char array (string).

  @note This macro expects a pointer to a dynas_char_arr
  or a similar string-like structure.

  @see dynas_char_arr
*/
#define dynas_strlen(dynamic_array) strlen((dynamic_array)->data)

#endif // DYNAMIC_ARRAY_SPELLBOOK_H
