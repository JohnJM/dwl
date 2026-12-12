/* spiral and dwindle, ported from dwm's fibonacci.c: the first window
 * takes mfact of the width, each following window halves the space left */
void
fibonacci(Monitor *m, int s)
{
	unsigned int i, n, nx, ny, nw, nh;
	Client *c;

	n = 0;
	wl_list_for_each(c, &clients, link)
		if (VISIBLEON(c, m) && !c->isfloating && !c->isfullscreen)
			n++;
	if (n == 0)
		return;

	nx = m->w.x;
	ny = 0;
	nw = m->w.width;
	nh = m->w.height;

	i = 0;
	wl_list_for_each(c, &clients, link) {
		if (!VISIBLEON(c, m) || c->isfloating || c->isfullscreen)
			continue;
		if ((i % 2 && nh / 2 > 2 * c->bw)
				|| (!(i % 2) && nw / 2 > 2 * c->bw)) {
			if (i < n - 1) {
				if (i % 2)
					nh /= 2;
				else
					nw /= 2;
				if ((i % 4) == 2 && !s)
					nx += nw;
				else if ((i % 4) == 3 && !s)
					ny += nh;
			}
			if ((i % 4) == 0) {
				if (s)
					ny += nh;
				else
					ny -= nh;
			} else if ((i % 4) == 1) {
				nx += nw;
			} else if ((i % 4) == 2) {
				ny += nh;
			} else if ((i % 4) == 3) {
				if (s)
					nx += nw;
				else
					nx -= nw;
			}
			if (i == 0) {
				if (n != 1)
					nw = (unsigned int)(m->w.width * m->mfact);
				ny = m->w.y;
			} else if (i == 1) {
				nw = m->w.width - nw;
			}
			i++;
		}
		tileresize(c, (struct wlr_box){.x = nx, .y = ny, .width = nw, .height = nh});
	}
}

void
dwindle(Monitor *m)
{
	fibonacci(m, 1);
}

void
spiral(Monitor *m)
{
	fibonacci(m, 0);
}
