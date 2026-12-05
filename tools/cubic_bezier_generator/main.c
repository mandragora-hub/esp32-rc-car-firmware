#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdint.h>

#define BEZIER_TABLE_SIZE 256

// https://tailwindcss.com/docs/transition-timing-function

typedef struct {
	float x;
	float y;
} point_t;

typedef struct {
	const char *name;
	point_t points[4];
} transition_t;

static const point_t initial_state = {
	.x = 0,
	.y = 0
};

static const point_t final_state = {
	.x = 1,
	.y = 1
};

const transition_t ease_linear_transition = {
	.name = "ease_linear_transition",
	.points = {
		initial_state,
		{.x = 0.5f, .y = 0.5f},
		{.x = 0.5f, .y = 0.5f},
		final_state
	},
};


const transition_t ease_in_transition = {
	.name = "ease_in_transition",
	.points = {
		initial_state,
		{.x = 0.4f, .y = 0},
		{.x = 1, .y = 1},
		final_state
	},
};

const transition_t ease_out_transition = {
	.name = "ease_out_transition",
	.points = {
		initial_state,
		{.x = 0, .y = 0},
		{.x = 0.2f, .y = 1},
		final_state
	},
};

const transition_t ease_in_out_transition = {
	.name = "ease_in_out_transition",
	.points = {
		initial_state,
		{.x = 0.4f, .y = 0},
		{.x = 0.2f, .y = 1},
		final_state
	},
};

const transition_t transitions[] = {
	ease_linear_transition,
	ease_in_transition,
	ease_out_transition,
	ease_in_out_transition
};

point_t cubic_bezier(point_t p0, point_t p1, point_t p2, point_t p3, float t) {
	float u = 1.0f - t;
	float tt = t * t;
	float uu = u * u;
	float uuu = uu * u;
	float ttt = tt * t;

	point_t p;
	p.x = (uuu * p0.x) + (3 * uu * t * p1.x) + (3 * u * tt * p2.x) + (ttt * p3.x);
	p.y = (uuu * p0.y) + (3 * uu * t * p1.y) + (3 * u * tt * p2.y) + (ttt * p3.y);

	return p;
}

int generate_bezier_table(const char *outfile) {
	FILE *file = NULL;
	file = fopen(outfile, "w+");
	if (file == NULL) return -1;

	// generate pragma guard
	fprintf(file, "#ifndef BEZIER_WAVEFORM_TABLE_H\n");
	fprintf(file, "#define BEZIER_WAVEFORM_TABLE_H\n");
	fprintf(file, "\n");
	fprintf(file, "#define BEZIER_TABLE_SIZE %d\n\n", BEZIER_TABLE_SIZE);

	uint8_t transitions_count = sizeof(transitions)/sizeof(transitions[0]);
	for (int j = 0; j < transitions_count; j++) {
		point_t p0 = transitions[j].points[0];
		point_t p1 = transitions[j].points[1];
		point_t p2 = transitions[j].points[2];
		point_t p3 = transitions[j].points[3];

		fprintf(file, "const float %s[] = {\n", transitions[j].name);

		int steps = BEZIER_TABLE_SIZE;
		for (int i = 0; i <= steps; i++) {
			float t = (float)i / steps;
			point_t pt = cubic_bezier(p0, p1, p2, p3, t);
			fprintf(file, "\t%.4f%c", pt.y, i == steps ? '\n' : ',');
			if ((i + 1) % 5 == 0) fprintf(file, "\n");
			//fprintf(file, "t = %.1f -> (%.2f, %.2f)\n", t, pt.x, pt.y);
		}

		fprintf(file, "};\n\n");
	}

	fprintf(file, "#endif //BEZIER_WAVEFORM_TABLE_H");
	fclose(file);
	return 0;
}

int main(int argc, char **argv) {
	printf("argc = %d\n", argc);

	//for (int i = 0; i < argc; i++) {
	//printf("argv[%d] = %s\n", i, *(argv + i));
	//}

	// TODO: parameterize the bezier table size. default 256 entries

	int opt;
	while ((opt = getopt(argc, argv, "o:")) != -1) {
		switch (opt) {
			case 'o':
				//printf("optarg = %s\n", optarg);
				if (generate_bezier_table(optarg) == 0) {
					printf("Job complete. %s written\n", optarg);
					return 0;
				} else {
					fprintf(stderr, "Error has ocurred\n");
					return -1;
				}
				break;
			default:
				fprintf(stderr, "Usage: %s [-o filename]\n", argv[0]);
				exit(EXIT_FAILURE);
		}
	}

	return 0;
}
