#include <stdio.h>
#include <math.h>
#include "MinePath.h"

static int checks, failures;

static void Check(bool ok, const char *what)
{
	++checks;
	if(!ok)
	{
		++failures;
		printf("FAIL: %s\n", what);
	}
}

int main(void)
{
	using vrv::mine::Point;
	// Our base at the origin, the nearest enemy base due east.
	const Point ours(0.0f, 0.0f);
	const Point theirs(1000.0f, 0.0f);
	{
		// One route far to the north, one across the enemy approach.
		const Point north[] = { Point(100.0f, 400.0f), Point(140.0f, 420.0f) };
		const Point approach[] = { Point(500.0f, 10.0f), Point(520.0f, -10.0f) };
		const Point *routes[] = { north, approach };
		const int counts[] = { 2, 2 };
		float score = 0.0f;
		Check(vrv::mine::Best(routes, counts, 2, ours, theirs, &score) == 1,
			"the route on the enemy's approach wins over a route away from it");
		Check(score < 30.0f, "the winning route scores near the approach line");
	}
	{
		// A route entirely inside our own base loses even when it is short.
		const Point home[] = { Point(20.0f, 20.0f), Point(40.0f, -20.0f) };
		const Point approach[] = { Point(500.0f, 10.0f), Point(520.0f, -10.0f) };
		const Point *routes[] = { home, approach };
		const int counts[] = { 2, 2 };
		Check(vrv::mine::Best(routes, counts, 2, ours, theirs) == 1,
			"a route inside our own base never wins over the enemy approach");
	}
	{
		// Between two routes on the approach, the one nearer its middle wins.
		const Point nearBase[] = { Point(100.0f, 5.0f), Point(150.0f, -5.0f) };
		const Point nearFront[] = { Point(500.0f, 5.0f), Point(550.0f, -5.0f) };
		const Point *routes[] = { nearBase, nearFront };
		const int counts[] = { 2, 2 };
		Check(vrv::mine::Best(routes, counts, 2, ours, theirs) == 1,
			"the route at the middle of the approach wins over one at our door");
	}
	{
		// A route without two points cannot be laid along.
		const Point single[] = { Point(500.0f, 0.0f) };
		const Point approach[] = { Point(500.0f, 10.0f), Point(520.0f, -10.0f) };
		const Point *routes[] = { single, approach };
		const int counts[] = { 1, 2 };
		Check(vrv::mine::Best(routes, counts, 2, ours, theirs) == 1,
			"a single-point path is skipped");
		Check(vrv::mine::Best(routes, counts, 1, ours, theirs) == -1,
			"no usable route returns -1");
	}
	printf("%s: %d mine path checks, %d failures.\n", failures ? "FAIL" : "PASS", checks, failures);
	return failures ? 1 : 0;
}
