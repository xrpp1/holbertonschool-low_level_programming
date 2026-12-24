#include <stdio.h>
#include <time.h>

#define DATASET_SIZE 50000
#define SEED_VALUE 42u

static int dataset[DATASET_SIZE];

/**
 * next_value - generates the next pseudo-random unsigned integer
 * @state: pointer to the current state
 *
 * Return: the updated state value
 */
static unsigned int next_value(unsigned int *state)
{
	*state = (*state * 1103515245u) + 12345u;
	return (*state);
}

/**
 * build_dataset - populates the dataset array with deterministic values
 */
static void build_dataset(void)
{
	unsigned int state;
	int i;

	state = SEED_VALUE;

	for (i = 0; i < DATASET_SIZE; i++)
		dataset[i] = (int)(next_value(&state) % 100000);
}

/**
 * process_dataset - applies arithmetic transformations to each dataset element
 */
static void process_dataset(void)
{
	int i;
	int v;

	for (i = 0; i < DATASET_SIZE; i++)
	{
		v = dataset[i];
		v = (v * 3) + (v / 7) - (v % 11);
		if (v < 0)
			v = -v;
		dataset[i] = v;
	}
}

/**
 * reduce_checksum - computes a rolling checksum over the dataset
 *
 * Return: the computed checksum
 */
static unsigned long reduce_checksum(void)
{
	unsigned long sum;
	int i;

	sum = 0;
	for (i = 0; i < DATASET_SIZE; i++)
		sum = (sum * 131ul) + (unsigned long)dataset[i];

	return (sum);
}

/**
 * main - runs and times the dataset build, process, and reduce phases
 *
 * Return: Always 0
 */
int main(void)
{
	unsigned long checksum;
	clock_t t_start, t_end, b_start, b_end;
	clock_t p_start, p_end, r_start, r_end;
	double t_sec, b_sec, p_sec, r_sec;

	t_start = clock();

	b_start = clock();
	build_dataset();
	b_end = clock();

	p_start = clock();
	process_dataset();
	p_end = clock();

	r_start = clock();
	checksum = reduce_checksum();
	r_end = clock();

	t_end = clock();

	if (checksum == 0ul)
		printf("impossible\n");

	t_sec = (double)(t_end - t_start) / (double)CLOCKS_PER_SEC;
	b_sec = (double)(b_end - b_start) / (double)CLOCKS_PER_SEC;
	p_sec = (double)(p_end - p_start) / (double)CLOCKS_PER_SEC;
	r_sec = (double)(r_end - r_start) / (double)CLOCKS_PER_SEC;

	printf("TOTAL seconds: %.6f\n", t_sec);
	printf("BUILD_DATA seconds: %.6f\n", b_sec);
	printf("PROCESS seconds: %.6f\n", p_sec);
	printf("REDUCE seconds: %.6f\n", r_sec);

	return (0);
}
