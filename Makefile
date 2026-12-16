NAME	= agents
CC		= cc
CFLAGS	= -Wall -Wextra -Werror -O2
INC		= -I include
SRCS	= src/add_edge.c \
	src/adj_add.c \
	src/alloc_adj.c \
	src/alloc_int.c \
	src/alloc_ll.c \
	src/anneal_loop.c \
	src/apply_move.c \
	src/better.c \
	src/build_initial.c \
	src/build_neighbors.c \
	src/calibrate.c \
	src/commit_totals.c \
	src/copy_order.c \
	src/ctx_alloc.c \
	src/ctx_free.c \
	src/edge_val.c \
	src/edges_ok.c \
	src/elapsed.c \
	src/eligible.c \
	src/eval_move.c \
	src/feasible.c \
	src/fill_one.c \
	src/find_valid.c \
	src/free_adj.c \
	src/guided_move.c \
	src/imax.c \
	src/imin.c \
	src/init_totals.c \
	src/insert_top.c \
	src/is_digit.c \
	src/is_nb.c \
	src/load.c \
	src/main.c \
	src/metropolis.c \
	src/move_hi.c \
	src/move_lo.c \
	src/moved_ok.c \
	src/mv_at.c \
	src/mv_pos.c \
	src/new_sums.c \
	src/next_char.c \
	src/next_move.c \
	src/objective.c \
	src/old_sums.c \
	src/open_window.c \
	src/parse_agents.c \
	src/parse_edges.c \
	src/parse_header.c \
	src/parse_limits.c \
	src/parse_matrix.c \
	src/pick.c \
	src/pick_nb.c \
	src/pick_next.c \
	src/place.c \
	src/pred_move.c \
	src/print_order.c \
	src/probe.c \
	src/propagate_limits.c \
	src/pull_hi.c \
	src/push_lo.c \
	src/push_topo.c \
	src/put_block.c \
	src/rand_dist.c \
	src/random_move.c \
	src/range_ok.c \
	src/read_frac.c \
	src/read_int.c \
	src/read_num.c \
	src/rebuild_from.c \
	src/record.c \
	src/release.c \
	src/reset_state.c \
	src/rng_next.c \
	src/run_anneal.c \
	src/run_bwd.c \
	src/run_fwd.c \
	src/save_block.c \
	src/shift_block.c \
	src/short_len.c \
	src/slide_left.c \
	src/slide_right.c \
	src/succ_move.c \
	src/swap_pos.c \
	src/target_after.c \
	src/target_before.c \
	src/time_limit.c \
	src/topo_sort.c \
	src/try_move.c \
	src/update_temp.c \
	src/wgain.c \
	src/wrisk.c \
	src/zero_tot.c
OBJS	= $(SRCS:src/%.c=obj/%.o)
HEADER	= include/agents.h
IN		?= tests/ex1.in
OUT		?= output.txt

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME) -lm

obj/%.o: src/%.c $(HEADER)
	@mkdir -p obj
	$(CC) $(CFLAGS) $(INC) -c $< -o $@

single: main.cpp

main.cpp: $(SRCS) $(HEADER)
	cat $(HEADER) $(SRCS) | grep -v '#include "agents.h"' > main.cpp

run: $(NAME)
	@test -f $(IN) || { echo "Erro: ficheiro de entrada '$(IN)' nao existe"; exit 1; }
	./$(NAME) < $(IN) > $(OUT)
	@echo "Entrada: $(IN)"
	@echo "Saida gravada em: $(OUT)"
	@cat $(OUT)

test: $(NAME)
	@for n in ex1 ex2; do \
		./$(NAME) < tests/$$n.in > tests/$$n.res; \
		echo "$$n -> $$(cat tests/$$n.res)   (esperado: $$(cat tests/$$n.out))"; \
	done
	@rm -f tests/*.res

clean:
	rm -rf obj

fclean: clean
	rm -f $(NAME) main.cpp output.txt

re: fclean all

.PHONY: all single run test clean fclean re