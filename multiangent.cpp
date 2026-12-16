/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   agents.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dev <dev@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by dev               #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by dev              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef AGENTS_H
# define AGENTS_H

# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <math.h>
# include <time.h>

# define K_HOT 0.3
# define K_COLD 0.01
# define CALIB_ITERS 3000
# define PHASE1_SPAN 1.5
# define K_NB 8
# define MAX_BLOCK 30
# define GUIDED_PCT 25

typedef long long			t_ll;
typedef unsigned long long	t_ull;

typedef struct s_adj
{
	int		*v;
	int		n;
}	t_adj;

typedef struct s_reader
{
	int		ch;
}	t_reader;

typedef struct s_tot
{
	t_ll	cost;
	t_ll	g;
	t_ll	e;
}	t_tot;

typedef struct s_move
{
	int		kind;
	int		a;
	int		b;
	int		len;
}	t_move;

typedef struct s_top
{
	double	val[K_NB];
	int		id[K_NB];
	int		cnt;
}	t_top;

typedef struct s_ctx
{
	int		n;
	int		m;
	t_ll	l0;
	t_ll	budget;
	t_ll	cost;
	t_ll	gi;
	t_ll	ei;
	t_ll	cbase;
	double	qsum;
	double	temp;
	double	t0;
	double	t1;
	double	lam;
	double	tb;
	double	te;
	int		mode;
	double	best_obj;
	double	pen_obj;
	int		has_valid;
	t_ull	rng;
	t_ll	*olen;
	t_ll	*pin;
	t_ll	*pout;
	t_ll	*tpre;
	int		*w;
	t_ll	*pc;
	t_ll	*pg;
	t_ll	*pe;
	t_adj	*pre;
	t_adj	*suc;
	int		*lo;
	int		*hi;
	int		*ord;
	int		*pos;
	int		*topo;
	int		*deg;
	int		topo_n;
	int		*best_ord;
	int		*pen_ord;
	int		knb;
	int		*nb_succ;
	int		*nb_pred;
	int		*tmp;
}	t_ctx;

double	read_num(t_reader *r);
t_ll	read_int(t_reader *r);
void	parse_header(t_ctx *c, t_reader *r);
void	parse_agents(t_ctx *c, t_reader *r);
void	parse_matrix(t_ctx *c, int which, t_reader *r);
void	parse_edges(t_ctx *c, t_reader *r);
void	parse_limits(t_ctx *c, t_reader *r);
int		ctx_alloc(t_ctx *c);
void	ctx_free(t_ctx *c);
void	adj_add(t_adj *a, int v);
void	topo_sort(t_ctx *c);
void	propagate_limits(t_ctx *c);
int		imin(int a, int b);
int		imax(int a, int b);
t_ull	rng_next(t_ctx *c);
void	copy_order(t_ctx *c, int *dst);
int		pick_next(t_ctx *c, int k);
void	build_initial(t_ctx *c);
double	objective(t_ctx *c, t_ll cost, t_ll g, t_ll e);
void	init_totals(t_ctx *c);
void	eval_move(t_ctx *c, t_move *m, t_tot *now);
void	commit_totals(t_ctx *c, t_move *m, t_tot *t);
void	apply_move(t_ctx *c, t_move *m);
int		feasible(t_ctx *c, t_move *m);
int		try_move(t_ctx *c, t_move *m, double *cur);
double	probe(t_ctx *c, t_move *m, double cur);
int		random_move(t_ctx *c, t_move *m);
void	calibrate(t_ctx *c, double cur);
double	elapsed(void);
double	time_limit(t_ctx *c);
int		update_temp(t_ctx *c);
void	run_anneal(t_ctx *c);
void	print_order(t_ctx *c);
t_ll	wgain(t_ctx *c, int a, int b);
t_ll	wrisk(t_ctx *c, int a, int b);
void	add_edge(t_ctx *c, t_tot *s, int a, int b);
void	zero_tot(t_tot *s);
void	rebuild_from(t_ctx *c, int start);
int		mv_at(t_ctx *c, t_move *m, int k);
int		mv_pos(t_move *m, int p);
int		move_lo(t_move *m);
int		move_hi(t_move *m);
void	shift_block(t_ctx *c, int from, int to, int len);
void	build_neighbors(t_ctx *c);
int		guided_move(t_ctx *c, t_move *m);
int		next_move(t_ctx *c, t_move *m);
int		is_nb(t_ctx *c, int u, int v);
int		run_fwd(t_ctx *c, int a);
int		run_bwd(t_ctx *c, int e);
int		short_len(t_ctx *c);
int		pick_nb(t_ctx *c, int *list, int x);

#endif
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dev <dev@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by dev               #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by dev              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


static int	load(t_ctx *c)
{
	t_reader	r;

	r.ch = getchar();
	parse_header(c, &r);
	if (ctx_alloc(c))
		return (1);
	parse_agents(c, &r);
	parse_matrix(c, 0, &r);
	parse_matrix(c, 1, &r);
	parse_edges(c, &r);
	parse_limits(c, &r);
	return (0);
}

int	main(void)
{
	t_ctx	c;

	memset(&c, 0, sizeof(c));
	c.rng = 712367;
	c.best_obj = -1e18;
	c.pen_obj = -1e18;
	if (load(&c))
	{
		ctx_free(&c);
		return (1);
	}
	build_neighbors(&c);
	topo_sort(&c);
	propagate_limits(&c);
	build_initial(&c);
	run_anneal(&c);
	print_order(&c);
	ctx_free(&c);
	return (0);
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reader.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dev <dev@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by dev               #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by dev              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


static int	is_digit(int c)
{
	return (c >= '0' && c <= '9');
}

static void	next_char(t_reader *r)
{
	r->ch = getchar();
}

static double	read_frac(t_reader *r)
{
	double	v;
	double	f;

	v = 0;
	f = 0.1;
	while (is_digit(r->ch))
	{
		v += f * (r->ch - '0');
		f *= 0.1;
		next_char(r);
	}
	return (v);
}

double	read_num(t_reader *r)
{
	double	v;

	while (r->ch != EOF && !is_digit(r->ch))
		next_char(r);
	v = 0;
	while (is_digit(r->ch))
	{
		v = v * 10 + (r->ch - '0');
		next_char(r);
	}
	if (r->ch == '.' || r->ch == ',')
	{
		next_char(r);
		v += read_frac(r);
	}
	return (v);
}

t_ll	read_int(t_reader *r)
{
	return ((t_ll)llround(read_num(r)));
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dev <dev@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by dev               #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by dev              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


void	parse_header(t_ctx *c, t_reader *r)
{
	c->n = (int)read_int(r);
	c->l0 = read_int(r);
	c->budget = read_int(r);
}

void	parse_agents(t_ctx *c, t_reader *r)
{
	int	i;

	i = 0;
	c->qsum = 0;
	while (i < c->n)
	{
		c->qsum += read_num(r);
		c->olen[i] = read_int(r);
		c->pin[i] = read_int(r);
		c->pout[i] = read_int(r);
		i++;
	}
}

void	parse_matrix(t_ctx *c, int which, t_reader *r)
{
	size_t	i;
	size_t	count;

	count = (size_t)c->n * (size_t)c->n;
	i = 0;
	while (i < count)
	{
		c->w[2 * i + which] = (int)llround(read_num(r) * 1000.0);
		i++;
	}
}

void	parse_edges(t_ctx *c, t_reader *r)
{
	int	i;
	int	u;
	int	v;

	c->m = (int)read_int(r);
	i = 0;
	while (i < c->m)
	{
		u = (int)read_int(r) - 1;
		v = (int)read_int(r) - 1;
		if (u >= 0 && v >= 0 && u < c->n && v < c->n)
		{
			adj_add(&c->suc[u], v);
			adj_add(&c->pre[v], u);
		}
		i++;
	}
}

void	parse_limits(t_ctx *c, t_reader *r)
{
	int	i;

	i = 0;
	while (i < c->n)
	{
		c->lo[i] = imax((int)read_int(r) - 1, 0);
		c->hi[i] = imin((int)read_int(r) - 1, c->n - 1);
		if (c->hi[i] < 0)
			c->hi[i] = c->n - 1;
		i++;
	}
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   memory.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dev <dev@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by dev               #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by dev              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


static int	alloc_ll(t_ctx *c)
{
	c->olen = (t_ll *)malloc(sizeof(t_ll) * c->n);
	c->pin = (t_ll *)malloc(sizeof(t_ll) * c->n);
	c->pout = (t_ll *)malloc(sizeof(t_ll) * c->n);
	c->tpre = (t_ll *)malloc(sizeof(t_ll) * (c->n + 1));
	c->pc = (t_ll *)malloc(sizeof(t_ll) * (c->n + 1));
	c->pg = (t_ll *)malloc(sizeof(t_ll) * (c->n + 1));
	c->pe = (t_ll *)malloc(sizeof(t_ll) * (c->n + 1));
	return (!c->olen || !c->pin || !c->pout || !c->tpre || !c->pc
		|| !c->pg || !c->pe);
}

static int	alloc_int(t_ctx *c)
{
	c->lo = (int *)malloc(sizeof(int) * c->n);
	c->hi = (int *)malloc(sizeof(int) * c->n);
	c->ord = (int *)malloc(sizeof(int) * c->n);
	c->pos = (int *)malloc(sizeof(int) * c->n);
	c->topo = (int *)malloc(sizeof(int) * c->n);
	c->deg = (int *)malloc(sizeof(int) * c->n);
	c->best_ord = (int *)malloc(sizeof(int) * c->n);
	c->pen_ord = (int *)malloc(sizeof(int) * c->n);
	c->tmp = (int *)malloc(sizeof(int) * c->n);
	c->nb_succ = (int *)malloc(sizeof(int) * c->n * K_NB);
	c->nb_pred = (int *)malloc(sizeof(int) * c->n * K_NB);
	return (!c->lo || !c->hi || !c->ord || !c->pos || !c->topo
		|| !c->deg || !c->best_ord || !c->pen_ord || !c->tmp
		|| !c->nb_succ || !c->nb_pred);
}

static int	alloc_adj(t_adj **a, int n)
{
	int	i;

	*a = (t_adj *)calloc(n, sizeof(t_adj));
	if (!*a)
		return (1);
	i = 0;
	while (i < n)
	{
		(*a)[i].v = (int *)malloc(sizeof(int) * n);
		if (!(*a)[i].v)
			return (1);
		i++;
	}
	return (0);
}

int	ctx_alloc(t_ctx *c)
{
	size_t	sq;

	if (c->n < 1 || alloc_ll(c) || alloc_int(c))
		return (1);
	sq = (size_t)c->n * (size_t)c->n;
	c->w = (int *)malloc(sizeof(int) * 2 * sq);
	if (!c->w)
		return (1);
	return (alloc_adj(&c->pre, c->n) || alloc_adj(&c->suc, c->n));
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dev <dev@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by dev               #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by dev              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


static void	free_adj(t_adj *a, int n)
{
	int	i;

	if (!a)
		return ;
	i = 0;
	while (i < n)
	{
		free(a[i].v);
		i++;
	}
	free(a);
}

void	ctx_free(t_ctx *c)
{
	free(c->olen);
	free(c->pin);
	free(c->pout);
	free(c->tpre);
	free(c->w);
	free(c->pc);
	free(c->pg);
	free(c->pe);
	free(c->lo);
	free(c->hi);
	free(c->ord);
	free(c->pos);
	free(c->topo);
	free(c->deg);
	free(c->best_ord);
	free(c->pen_ord);
	free(c->tmp);
	free(c->nb_succ);
	free(c->nb_pred);
	free_adj(c->pre, c->n);
	free_adj(c->suc, c->n);
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   graph.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dev <dev@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by dev               #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by dev              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


void	adj_add(t_adj *a, int v)
{
	a->v[a->n] = v;
	a->n++;
}

static void	push_topo(t_ctx *c, int v)
{
	c->topo[c->topo_n] = v;
	c->topo_n++;
}

static void	release(t_ctx *c, int u)
{
	int	k;
	int	v;

	k = 0;
	while (k < c->suc[u].n)
	{
		v = c->suc[u].v[k];
		c->deg[v]--;
		if (c->deg[v] == 0)
			push_topo(c, v);
		k++;
	}
}

void	topo_sort(t_ctx *c)
{
	int	i;
	int	h;

	i = 0;
	c->topo_n = 0;
	while (i < c->n)
	{
		c->deg[i] = c->pre[i].n;
		if (c->deg[i] == 0)
			push_topo(c, i);
		i++;
	}
	h = 0;
	while (h < c->topo_n)
	{
		release(c, c->topo[h]);
		h++;
	}
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   limits.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dev <dev@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by dev               #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by dev              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


static void	push_lo(t_ctx *c, int u)
{
	int	k;
	int	v;

	k = 0;
	while (k < c->suc[u].n)
	{
		v = c->suc[u].v[k];
		c->lo[v] = imax(c->lo[v], c->lo[u] + 1);
		k++;
	}
}

static void	pull_hi(t_ctx *c, int u)
{
	int	k;
	int	v;

	k = 0;
	while (k < c->suc[u].n)
	{
		v = c->suc[u].v[k];
		c->hi[u] = imin(c->hi[u], c->hi[v] - 1);
		k++;
	}
}

void	propagate_limits(t_ctx *c)
{
	int	h;

	h = 0;
	while (h < c->topo_n)
	{
		push_lo(c, c->topo[h]);
		h++;
	}
	h = c->topo_n - 1;
	while (h >= 0)
	{
		pull_hi(c, c->topo[h]);
		h--;
	}
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   util.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dev <dev@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by dev               #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by dev              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


int	imin(int a, int b)
{
	if (a < b)
		return (a);
	return (b);
}

int	imax(int a, int b)
{
	if (a > b)
		return (a);
	return (b);
}

t_ull	rng_next(t_ctx *c)
{
	c->rng ^= c->rng << 13;
	c->rng ^= c->rng >> 7;
	c->rng ^= c->rng << 17;
	return (c->rng);
}

void	copy_order(t_ctx *c, int *dst)
{
	int	k;

	k = 0;
	while (k < c->n)
	{
		dst[k] = c->ord[k];
		k++;
	}
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pick.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dev <dev@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by dev               #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by dev              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


static int	better(t_ctx *c, int i, int best)
{
	if (best < 0 || c->hi[i] < c->hi[best])
		return (1);
	if (c->hi[i] != c->hi[best])
		return (0);
	return (c->olen[i] * c->pin[best] < c->olen[best] * c->pin[i]);
}

static int	eligible(t_ctx *c, int i, int k, int pass)
{
	if (c->pos[i] >= 0)
		return (0);
	if (pass == 2)
		return (1);
	if (c->deg[i] != c->pre[i].n)
		return (0);
	if (pass == 0 && c->lo[i] > k)
		return (0);
	return (1);
}

static int	pick(t_ctx *c, int k, int pass)
{
	int	i;
	int	best;

	i = 0;
	best = -1;
	while (i < c->n)
	{
		if (eligible(c, i, k, pass) && better(c, i, best))
			best = i;
		i++;
	}
	return (best);
}

int	pick_next(t_ctx *c, int k)
{
	int	best;

	best = pick(c, k, 0);
	if (best < 0)
		best = pick(c, k, 1);
	if (best < 0)
		best = pick(c, k, 2);
	return (best);
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_order.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dev <dev@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by dev               #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by dev              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


static void	reset_state(t_ctx *c)
{
	int	i;

	i = 0;
	while (i < c->n)
	{
		c->pos[i] = -1;
		c->deg[i] = 0;
		i++;
	}
}

static void	place(t_ctx *c, int k, int a)
{
	int	j;

	c->ord[k] = a;
	c->pos[a] = k;
	j = 0;
	while (j < c->suc[a].n)
	{
		c->deg[c->suc[a].v[j]]++;
		j++;
	}
}

void	build_initial(t_ctx *c)
{
	int	k;

	reset_state(c);
	k = 0;
	while (k < c->n)
	{
		place(c, k, pick_next(c, k));
		k++;
	}
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   score.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dev <dev@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by dev               #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by dev              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


double	objective(t_ctx *c, t_ll cost, t_ll g, t_ll e)
{
	double	excess;
	double	b;

	b = (double)c->budget;
	if (c->mode == 1)
		return (-(double)cost / b);
	excess = 0;
	if (cost > c->budget)
		excess = (double)(cost - c->budget) / b;
	return (log(c->qsum + (double)g / 1000.0 + 1e-9) - (double)cost / b
		- 0.002 * (double)e / 1000.0 - 60.0 * excess);
}

void	rebuild_from(t_ctx *c, int start)
{
	int	k;

	k = start;
	while (k < c->n)
	{
		c->tpre[k + 1] = c->tpre[k] + c->olen[c->ord[k]];
		c->pc[k + 1] = c->pc[k] + c->pin[c->ord[k]] * c->tpre[k];
		c->pg[k + 1] = c->pg[k];
		c->pe[k + 1] = c->pe[k];
		if (k + 1 < c->n)
		{
			c->pg[k + 1] += wgain(c, c->ord[k], c->ord[k + 1]);
			c->pe[k + 1] += wrisk(c, c->ord[k], c->ord[k + 1]);
		}
		k++;
	}
}

void	init_totals(t_ctx *c)
{
	int	k;

	c->cbase = 0;
	k = 0;
	while (k < c->n)
	{
		c->cbase += c->pout[k] * c->olen[k];
		k++;
	}
	c->tpre[0] = c->l0;
	c->pc[0] = 0;
	c->pg[0] = 0;
	c->pe[0] = 0;
	rebuild_from(c, 0);
	c->cost = c->cbase + c->pc[c->n];
	c->gi = c->pg[c->n];
	c->ei = c->pe[c->n];
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validity.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dev <dev@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by dev               #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by dev              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


static int	range_ok(t_ctx *c, t_move *m)
{
	int	k;
	int	x;

	k = move_lo(m);
	while (k <= move_hi(m))
	{
		x = mv_at(c, m, k);
		if (k < c->lo[x] || k > c->hi[x])
			return (0);
		k++;
	}
	return (1);
}

static int	edges_ok(t_ctx *c, t_move *m, int x)
{
	int	k;
	int	np;

	np = mv_pos(m, c->pos[x]);
	k = 0;
	while (k < c->pre[x].n)
	{
		if (mv_pos(m, c->pos[c->pre[x].v[k]]) >= np)
			return (0);
		k++;
	}
	k = 0;
	while (k < c->suc[x].n)
	{
		if (mv_pos(m, c->pos[c->suc[x].v[k]]) <= np)
			return (0);
		k++;
	}
	return (1);
}

static int	moved_ok(t_ctx *c, t_move *m)
{
	int	k;

	if (m->kind == 0)
		return (edges_ok(c, m, c->ord[m->a])
			&& edges_ok(c, m, c->ord[m->b]));
	k = 0;
	while (k < m->len)
	{
		if (!edges_ok(c, m, c->ord[m->a + k]))
			return (0);
		k++;
	}
	return (1);
}

int	feasible(t_ctx *c, t_move *m)
{
	return (range_ok(c, m) && moved_ok(c, m));
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   moves.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dev <dev@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by dev               #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by dev              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


static void	swap_pos(t_ctx *c, int a, int b)
{
	int	x;

	x = c->ord[a];
	c->ord[a] = c->ord[b];
	c->ord[b] = x;
	c->pos[c->ord[a]] = a;
	c->pos[c->ord[b]] = b;
}

void	apply_move(t_ctx *c, t_move *m)
{
	if (m->kind == 0)
		swap_pos(c, m->a, m->b);
	else
		shift_block(c, m->a, m->b, m->len);
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   timing.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dev <dev@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by dev               #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by dev              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


double	elapsed(void)
{
	return ((double)clock() / CLOCKS_PER_SEC);
}

double	time_limit(t_ctx *c)
{
	if (c->n <= 8)
		return (0.3);
	return (4.3);
}

int	update_temp(t_ctx *c)
{
	double	el;

	el = elapsed();
	if (el > c->te)
		return (0);
	c->temp = c->t0 * pow(c->t1 / c->t0, (el - c->tb) / (c->te - c->tb));
	return (1);
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   anneal.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dev <dev@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by dev               #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by dev              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


static void	record(t_ctx *c, double cur)
{
	if (c->cost <= c->budget && (!c->has_valid || cur > c->best_obj))
	{
		c->best_obj = cur;
		c->has_valid = 1;
		copy_order(c, c->best_ord);
	}
	if (!c->has_valid && cur > c->pen_obj)
	{
		c->pen_obj = cur;
		copy_order(c, c->pen_ord);
	}
}

static void	anneal_loop(t_ctx *c, double *cur)
{
	t_move	m;
	t_ll	it;

	it = 0;
	while (c->n >= 2)
	{
		if ((it & 255) == 0 && !update_temp(c))
			break ;
		it++;
		if (next_move(c, &m) && try_move(c, &m, cur) && c->mode == 0)
			record(c, *cur);
		if (c->mode == 1 && c->cost <= c->budget)
			break ;
	}
}

static void	open_window(t_ctx *c, double cur, double span)
{
	double	limit;

	calibrate(c, cur);
	limit = time_limit(c);
	c->tb = elapsed();
	c->te = c->tb + span;
	if (c->te > limit)
		c->te = limit;
}

static void	find_valid(t_ctx *c, double *cur)
{
	c->mode = 1;
	*cur = objective(c, c->cost, c->gi, c->ei);
	open_window(c, *cur, PHASE1_SPAN);
	anneal_loop(c, cur);
	c->mode = 0;
	*cur = objective(c, c->cost, c->gi, c->ei);
	record(c, *cur);
}

void	run_anneal(t_ctx *c)
{
	double	cur;

	init_totals(c);
	c->mode = 0;
	cur = objective(c, c->cost, c->gi, c->ei);
	record(c, cur);
	if (c->cost > c->budget)
		find_valid(c, &cur);
	open_window(c, cur, 1e9);
	anneal_loop(c, &cur);
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   output.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dev <dev@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by dev               #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by dev              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


void	print_order(t_ctx *c)
{
	int	*out;
	int	k;

	out = c->pen_ord;
	if (c->has_valid)
		out = c->best_ord;
	k = 0;
	while (k < c->n)
	{
		printf("%d", out[k] + 1);
		if (k + 1 < c->n)
			printf(" ");
		else
			printf("\n");
		k++;
	}
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   segment.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dev <dev@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by dev               #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by dev              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


static void	old_sums(t_ctx *c, t_move *m, t_tot *o)
{
	int	lo;
	int	hi;
	int	s;
	int	e;

	lo = move_lo(m);
	hi = move_hi(m);
	s = imax(lo - 1, 0);
	e = imin(hi, c->n - 2);
	o->cost = c->pc[hi + 1] - c->pc[lo];
	o->g = c->pg[e + 1] - c->pg[s];
	o->e = c->pe[e + 1] - c->pe[s];
}

static void	new_sums(t_ctx *c, t_move *m, t_tot *s)
{
	t_ll	t;
	int		k;
	int		prev;
	int		x;
	int		lo;

	lo = move_lo(m);
	t = c->tpre[lo];
	prev = -1;
	if (lo > 0)
		prev = c->ord[lo - 1];
	zero_tot(s);
	k = lo;
	while (k <= move_hi(m))
	{
		x = mv_at(c, m, k);
		s->cost += c->pin[x] * t;
		t += c->olen[x];
		add_edge(c, s, prev, x);
		prev = x;
		k++;
	}
	if (k < c->n)
		add_edge(c, s, prev, c->ord[k]);
}

void	eval_move(t_ctx *c, t_move *m, t_tot *now)
{
	t_tot	old;

	old_sums(c, m, &old);
	new_sums(c, m, now);
	now->cost += c->cost - old.cost;
	now->g += c->gi - old.g;
	now->e += c->ei - old.e;
}

void	commit_totals(t_ctx *c, t_move *m, t_tot *t)
{
	c->cost = t->cost;
	c->gi = t->g;
	c->ei = t->e;
	rebuild_from(c, imax(move_lo(m) - 1, 0));
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   trial.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dev <dev@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by dev               #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by dev              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


static int	metropolis(t_ctx *c, double nv, double cur)
{
	double	r;

	if (nv >= cur)
		return (1);
	if (cur - nv > 40.0 * c->temp)
		return (0);
	r = (double)(rng_next(c) % 1000000) / 1e6;
	return (exp((nv - cur) / c->temp) > r);
}

int	try_move(t_ctx *c, t_move *m, double *cur)
{
	t_tot	now;
	double	nv;

	if (!feasible(c, m))
		return (0);
	eval_move(c, m, &now);
	nv = objective(c, now.cost, now.g, now.e);
	if (!metropolis(c, nv, *cur))
		return (0);
	apply_move(c, m);
	commit_totals(c, m, &now);
	*cur = nv;
	return (1);
}

double	probe(t_ctx *c, t_move *m, double cur)
{
	t_tot	now;

	if (!feasible(c, m))
		return (0);
	eval_move(c, m, &now);
	if (c->mode == 0 && now.cost > c->budget)
		return (0);
	return (fabs(objective(c, now.cost, now.g, now.e) - cur));
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   calib.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dev <dev@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by dev               #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by dev              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


static int	rand_dist(t_ctx *c)
{
	t_ull	w;

	w = 1 + rng_next(c) % (t_ull)c->n;
	w = 1 + rng_next(c) % w;
	w = 1 + rng_next(c) % w;
	return ((int)(1 + rng_next(c) % w));
}

int	random_move(t_ctx *c, t_move *m)
{
	int	d;

	m->a = (int)(rng_next(c) % (t_ull)c->n);
	d = rand_dist(c);
	m->b = m->a + d;
	if (rng_next(c) % 2 == 0)
		m->b = m->a - d;
	m->len = 1;
	m->kind = 1;
	if (rng_next(c) % 3 == 0)
		m->kind = 0;
	return (m->b >= 0 && m->b < c->n);
}

void	calibrate(t_ctx *c, double cur)
{
	t_move	m;
	double	sum;
	double	d;
	int		cnt;
	int		i;

	sum = 0;
	cnt = 0;
	i = 0;
	while (c->n >= 2 && i < CALIB_ITERS)
	{
		if (random_move(c, &m))
		{
			d = probe(c, &m, cur);
			sum += d;
			if (d > 0)
				cnt++;
		}
		i++;
	}
	d = 1e-3;
	if (cnt > 0)
		d = sum / cnt;
	c->t0 = d * K_HOT;
	c->t1 = d * K_COLD;
}

int	next_move(t_ctx *c, t_move *m)
{
	if (c->knb > 0 && (int)(rng_next(c) % 100) < GUIDED_PCT)
		return (guided_move(c, m));
	return (random_move(c, m));
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   blocks.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dev <dev@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by dev               #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by dev              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


static void	save_block(t_ctx *c, int from, int len)
{
	int	k;

	k = 0;
	while (k < len)
	{
		c->tmp[k] = c->ord[from + k];
		k++;
	}
}

static void	slide_left(t_ctx *c, int from, int to, int len)
{
	int	k;

	k = from;
	while (k < to)
	{
		c->ord[k] = c->ord[k + len];
		c->pos[c->ord[k]] = k;
		k++;
	}
}

static void	slide_right(t_ctx *c, int from, int to, int len)
{
	int	k;

	k = from + len - 1;
	while (k >= to + len)
	{
		c->ord[k] = c->ord[k - len];
		c->pos[c->ord[k]] = k;
		k--;
	}
}

static void	put_block(t_ctx *c, int to, int len)
{
	int	k;

	k = 0;
	while (k < len)
	{
		c->ord[to + k] = c->tmp[k];
		c->pos[c->tmp[k]] = to + k;
		k++;
	}
}

void	shift_block(t_ctx *c, int from, int to, int len)
{
	save_block(c, from, len);
	if (to > from)
		slide_left(c, from, to, len);
	else
		slide_right(c, from, to, len);
	put_block(c, to, len);
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   neighbors.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dev <dev@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by dev               #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by dev              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


static void	insert_top(t_top *t, int cap, double v, int id)
{
	int	k;

	if (t->cnt == cap && v <= t->val[cap - 1])
		return ;
	k = t->cnt;
	if (k == cap)
		k--;
	else
		t->cnt++;
	while (k > 0 && t->val[k - 1] < v)
	{
		t->val[k] = t->val[k - 1];
		t->id[k] = t->id[k - 1];
		k--;
	}
	t->val[k] = v;
	t->id[k] = id;
}

static double	edge_val(t_ctx *c, int x, int j, int dir)
{
	int	a;
	int	b;

	a = x;
	b = j;
	if (dir == 1)
	{
		a = j;
		b = x;
	}
	return ((double)wgain(c, a, b) - c->lam * (double)wrisk(c, a, b));
}

static void	fill_one(t_ctx *c, int x, int dir, int *dst)
{
	t_top	t;
	int		j;

	t.cnt = 0;
	j = 0;
	while (j < c->n)
	{
		if (j != x)
			insert_top(&t, c->knb, edge_val(c, x, j, dir), j);
		j++;
	}
	j = 0;
	while (j < c->knb)
	{
		dst[j] = t.id[j];
		j++;
	}
}

void	build_neighbors(t_ctx *c)
{
	int	x;

	c->knb = imin(K_NB, c->n - 1);
	c->lam = 0.002 * (c->qsum + 50.0 * (c->n - 1));
	x = 0;
	while (c->knb > 0 && x < c->n)
	{
		fill_one(c, x, 0, c->nb_succ + x * K_NB);
		fill_one(c, x, 1, c->nb_pred + x * K_NB);
		x++;
	}
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   guided.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dev <dev@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by dev               #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by dev              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


int	is_nb(t_ctx *c, int u, int v)
{
	int	k;

	k = 0;
	while (k < c->knb)
	{
		if (c->nb_succ[u * K_NB + k] == v)
			return (1);
		k++;
	}
	return (0);
}

int	run_fwd(t_ctx *c, int a)
{
	int	len;

	len = 1;
	while (a + len < c->n && len < MAX_BLOCK
		&& is_nb(c, c->ord[a + len - 1], c->ord[a + len]))
		len++;
	return (len);
}

int	run_bwd(t_ctx *c, int e)
{
	int	len;

	len = 1;
	while (e - len >= 0 && len < MAX_BLOCK
		&& is_nb(c, c->ord[e - len], c->ord[e - len + 1]))
		len++;
	return (len);
}

int	short_len(t_ctx *c)
{
	t_ull	w;

	w = 1 + rng_next(c) % MAX_BLOCK;
	return ((int)(1 + rng_next(c) % w));
}

int	pick_nb(t_ctx *c, int *list, int x)
{
	return (list[x * K_NB + (int)(rng_next(c) % (t_ull)c->knb)]);
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   guided_move.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dev <dev@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by dev               #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by dev              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


static int	target_after(int a, int len, int py)
{
	if (py >= a && py < a + len)
		return (-1);
	if (py < a)
		return (py + 1);
	return (py - len + 1);
}

static int	target_before(int a, int len, int pz)
{
	if (pz >= a && pz < a + len)
		return (-1);
	if (pz < a)
		return (pz);
	return (pz - len);
}

static int	pred_move(t_ctx *c, t_move *m)
{
	int	y;

	m->a = (int)(rng_next(c) % (t_ull)c->n);
	m->len = short_len(c);
	if (rng_next(c) % 2 == 0)
		m->len = run_fwd(c, m->a);
	if (m->a + m->len > c->n)
		return (0);
	y = pick_nb(c, c->nb_pred, c->ord[m->a]);
	m->b = target_after(m->a, m->len, c->pos[y]);
	return (m->b >= 0 && m->b != m->a);
}

static int	succ_move(t_ctx *c, t_move *m)
{
	int	t;
	int	z;

	t = (int)(rng_next(c) % (t_ull)c->n);
	m->len = short_len(c);
	if (rng_next(c) % 2 == 0)
		m->len = run_bwd(c, c->pos[t]);
	m->a = c->pos[t] - m->len + 1;
	if (m->a < 0)
		return (0);
	z = pick_nb(c, c->nb_succ, t);
	m->b = target_before(m->a, m->len, c->pos[z]);
	return (m->b >= 0 && m->b != m->a);
}

int	guided_move(t_ctx *c, t_move *m)
{
	m->kind = 1;
	if (rng_next(c) % 2 == 0)
		return (pred_move(c, m));
	return (succ_move(c, m));
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   weights.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dev <dev@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by dev               #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by dev              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


t_ll	wgain(t_ctx *c, int a, int b)
{
	return (c->w[2 * ((size_t)a * c->n + b)]);
}

t_ll	wrisk(t_ctx *c, int a, int b)
{
	return (c->w[2 * ((size_t)a * c->n + b) + 1]);
}

void	add_edge(t_ctx *c, t_tot *s, int a, int b)
{
	if (a < 0)
		return ;
	s->g += wgain(c, a, b);
	s->e += wrisk(c, a, b);
}

void	zero_tot(t_tot *s)
{
	s->cost = 0;
	s->g = 0;
	s->e = 0;
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   view.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dev <dev@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by dev               #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by dev              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


int	move_lo(t_move *m)
{
	return (imin(m->a, m->b));
}

int	move_hi(t_move *m)
{
	return (imax(m->a, m->b) + m->len - 1);
}

int	mv_at(t_ctx *c, t_move *m, int k)
{
	if (m->kind == 0)
	{
		if (k == m->a)
			return (c->ord[m->b]);
		if (k == m->b)
			return (c->ord[m->a]);
		return (c->ord[k]);
	}
	if (k >= m->b && k < m->b + m->len)
		return (c->ord[m->a + k - m->b]);
	if (m->b > m->a)
		return (c->ord[k + m->len]);
	return (c->ord[k - m->len]);
}

int	mv_pos(t_move *m, int p)
{
	if (m->kind == 0)
	{
		if (p == m->a)
			return (m->b);
		if (p == m->b)
			return (m->a);
		return (p);
	}
	if (p >= m->a && p < m->a + m->len)
		return (p + m->b - m->a);
	if (m->b > m->a && p >= m->a + m->len && p < m->b + m->len)
		return (p - m->len);
	if (m->b < m->a && p >= m->b && p < m->a)
		return (p + m->len);
	return (p);
}