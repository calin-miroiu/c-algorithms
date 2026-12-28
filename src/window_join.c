/*
 * Sliding window join over a stream of (timestamp, value) events.
 *
 * Input:  the window size, then events in chronological order, ended by "0 0".
 * Output: "<lcm> <gcd>" of the values of every two events that are at most
 *         `window` time units apart.
 */
#include <stdio.h>
#include <stdlib.h>

typedef unsigned long long u64;

typedef struct {
	u64 time;
	u64 value;
} Event;

typedef struct {
	Event *items;
	size_t count;
	size_t capacity;
} EventList;

static u64 gcd(u64 a, u64 b)
{
	while (b != 0) {
		u64 rest = a % b;

		a = b;
		b = rest;
	}
	return a;
}

static int append(EventList *list, Event event)
{
	if (list->count == list->capacity) {
		size_t capacity = list->capacity ? list->capacity * 2 : 64;
		Event *items = realloc(list->items, capacity * sizeof(Event));

		if (!items)
			return 0;
		list->items = items;
		list->capacity = capacity;
	}
	list->items[list->count++] = event;
	return 1;
}

static int read_events(EventList *list)
{
	Event event;

	while (scanf("%llu %llu", &event.time, &event.value) == 2) {
		if (event.time == 0)
			return 1;
		if (event.value == 0 ||
		    (list->count > 0 &&
		     event.time < list->items[list->count - 1].time)) {
			fprintf(stderr, "Events must be in chronological order "
					"and have positive values\n");
			return 0;
		}
		if (!append(list, event)) {
			fprintf(stderr, "Out of memory\n");
			return 0;
		}
	}
	fprintf(stderr, "The event list must end with 0 0\n");
	return 0;
}

static void join(const EventList *list, u64 window)
{
	for (size_t i = 0; i < list->count; i++) {
		const Event *first = &list->items[i];

		/* Events are sorted, so the first one too far ends the search. */
		for (size_t j = i + 1; j < list->count; j++) {
			const Event *second = &list->items[j];

			if (second->time - first->time > window)
				break;

			u64 divisor = gcd(first->value, second->value);

			printf("%llu %llu\n",
			       first->value / divisor * second->value, divisor);
		}
	}
}

int main(void)
{
	EventList list = { 0 };
	u64 window;
	int ok = 0;

	if (scanf("%llu", &window) != 1)
		fprintf(stderr, "Missing window size\n");
	else
		ok = read_events(&list);
	if (ok)
		join(&list, window);
	free(list.items);
	return ok ? EXIT_SUCCESS : EXIT_FAILURE;
}
