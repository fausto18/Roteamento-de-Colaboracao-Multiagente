/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   agents.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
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

int		is_digit(int c);
void	next_char(t_reader *r);
double	read_frac(t_reader *r);
double	read_num(t_reader *r);
t_ll	read_int(t_reader *r);

void	parse_header(t_ctx *c, t_reader *r);
void	parse_agents(t_ctx *c, t_reader *r);
void	parse_matrix(t_ctx *c, int which, t_reader *r);
void	parse_edges(t_ctx *c, t_reader *r);
void	parse_limits(t_ctx *c, t_reader *r);

int		alloc_ll(t_ctx *c);
int		alloc_int(t_ctx *c);
int		alloc_adj(t_adj **a, int n);
int		ctx_alloc(t_ctx *c);

void	free_adj(t_adj *a, int n);
void	ctx_free(t_ctx *c);

void	adj_add(t_adj *a, int v);
void	push_topo(t_ctx *c, int v);
void	release(t_ctx *c, int u);
void	topo_sort(t_ctx *c);

void	push_lo(t_ctx *c, int u);
void	pull_hi(t_ctx *c, int u);
void	propagate_limits(t_ctx *c);

int		imin(int a, int b);
int		imax(int a, int b);
t_ull	rng_next(t_ctx *c);
void	copy_order(t_ctx *c, int *dst);

int		better(t_ctx *c, int i, int best);
int		eligible(t_ctx *c, int i, int k, int pass);
int		pick(t_ctx *c, int k, int pass);
int		pick_next(t_ctx *c, int k);

void	reset_state(t_ctx *c);
void	place(t_ctx *c, int k, int a);
void	build_initial(t_ctx *c);

double	objective(t_ctx *c, t_ll cost, t_ll g, t_ll e);
void	rebuild_from(t_ctx *c, int start);
void	init_totals(t_ctx *c);

int		range_ok(t_ctx *c, t_move *m);
int		edges_ok(t_ctx *c, t_move *m, int x);
int		moved_ok(t_ctx *c, t_move *m);
int		feasible(t_ctx *c, t_move *m);

void	swap_pos(t_ctx *c, int a, int b);
void	apply_move(t_ctx *c, t_move *m);

double	elapsed(void);
double	time_limit(t_ctx *c);
int		update_temp(t_ctx *c);

void	record(t_ctx *c, double cur);
void	anneal_loop(t_ctx *c, double *cur);
void	open_window(t_ctx *c, double cur, double span);
void	find_valid(t_ctx *c, double *cur);
void	run_anneal(t_ctx *c);

void	print_order(t_ctx *c);

void	old_sums(t_ctx *c, t_move *m, t_tot *o);
void	new_sums(t_ctx *c, t_move *m, t_tot *s);
void	eval_move(t_ctx *c, t_move *m, t_tot *now);
void	commit_totals(t_ctx *c, t_move *m, t_tot *t);

int		metropolis(t_ctx *c, double nv, double cur);
int		try_move(t_ctx *c, t_move *m, double *cur);
double	probe(t_ctx *c, t_move *m, double cur);

int		rand_dist(t_ctx *c);
int		random_move(t_ctx *c, t_move *m);
void	calibrate(t_ctx *c, double cur);
int		next_move(t_ctx *c, t_move *m);

void	save_block(t_ctx *c, int from, int len);
void	slide_left(t_ctx *c, int from, int to, int len);
void	slide_right(t_ctx *c, int from, int to, int len);
void	put_block(t_ctx *c, int to, int len);
void	shift_block(t_ctx *c, int from, int to, int len);

void	insert_top(t_top *t, int cap, double v, int id);
double	edge_val(t_ctx *c, int x, int j, int dir);
void	fill_one(t_ctx *c, int x, int dir, int *dst);
void	build_neighbors(t_ctx *c);

int		is_nb(t_ctx *c, int u, int v);
int		run_fwd(t_ctx *c, int a);
int		run_bwd(t_ctx *c, int e);
int		short_len(t_ctx *c);
int		pick_nb(t_ctx *c, int *list, int x);

int		target_after(int a, int len, int py);
int		target_before(int a, int len, int pz);
int		pred_move(t_ctx *c, t_move *m);
int		succ_move(t_ctx *c, t_move *m);
int		guided_move(t_ctx *c, t_move *m);

t_ll	wgain(t_ctx *c, int a, int b);
t_ll	wrisk(t_ctx *c, int a, int b);
void	add_edge(t_ctx *c, t_tot *s, int a, int b);
void	zero_tot(t_tot *s);

int		move_lo(t_move *m);
int		move_hi(t_move *m);
int		mv_at(t_ctx *c, t_move *m, int k);
int		mv_pos(t_move *m, int p);

int		load(t_ctx *c);

#endif
