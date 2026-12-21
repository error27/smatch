#define __rcu    __attribute__((address_space(__rcu)))
#define __kernel __attribute__((address_space(0)))
#define __force  __attribute__((force))
#define same(a, b) __builtin_types_compatible_p(typeof(a), b)

struct node { int value; };

static void test(struct node __rcu *p, const int __rcu *r)
{
	typedef typeof(*p) entry_t;
	typeof(*p) __kernel *q = (typeof(*p) __force __kernel *)p;

	_Static_assert(same(*q, struct node), "default");
	_Static_assert(same((__kernel typeof(*r) __force *)r, const int *), "prefix");
	_Static_assert(same((typeof(*p) __force *)p, struct node __rcu *), "preserve");
	_Static_assert(same(entry_t *, struct node __rcu *), "typedef");
	_Static_assert(!same(p, struct node *), "original address space");
}

/*
 * check-name: explicit default address space on typeof
 * check-error-start
 * check-error-end
 */
