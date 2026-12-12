/* tcl (three columns), ported from dwm's tcl.c: the master takes mfact of
 * the width in the middle, the other windows are split between a right
 * and a left column; with two windows the second one goes right of the master */
void
tcl(Monitor *m)
{
	int i, j, n, mw, sw, w, rh, lh, ry, ly;
	Client *c;

	n = 0;
	wl_list_for_each(c, &clients, link)
		if (VISIBLEON(c, m) && !c->isfloating && !c->isfullscreen)
			n++;
	if (n == 0)
		return;

	mw = (int)(m->mfact * m->w.width);
	sw = (m->w.width - mw) / 2;
	n--; /* windows besides the master */
	w = (m->w.width - mw) / ((n > 1) + 1);
	rh = n > 1 ? m->w.height / (n / 2) : m->w.height;
	if (rh < m->b.real_height)
		rh = m->w.height;
	lh = n > 0 ? m->w.height / ((n + 1) / 2) : m->w.height;
	if (lh < m->b.real_height)
		lh = m->w.height;
	ry = ly = m->w.y;

	i = 0;
	wl_list_for_each(c, &clients, link) {
		if (!VISIBLEON(c, m) || c->isfloating || c->isfullscreen)
			continue;
		if (i == 0) {
			tileresize(c, (struct wlr_box){.x = n < 2 ? m->w.x : m->w.x + sw, .y = m->w.y,
				.width = n == 0 ? m->w.width : mw, .height = m->w.height});
		} else if (n > 1 && i <= n / 2) {
			/* right column: the first n / 2 windows */
			tileresize(c, (struct wlr_box){.x = m->w.x + mw + sw, .y = ry, .width = w,
				.height = i == n / 2 ? m->w.y + m->w.height - ry : rh});
			if (rh != m->w.height)
				ry += rh;
		} else {
			/* left column (right of the master if it is the only other window;
			 * dwm uses x = mw there, which is the same on a monitor at x = 0) */
			j = i - 1 - (n > 1 ? n / 2 : 0);
			tileresize(c, (struct wlr_box){.x = n == 1 ? m->w.x + mw : m->w.x, .y = ly, .width = w,
				.height = j + 1 == (n + 1) / 2 ? m->w.y + m->w.height - ly : lh});
			if (lh != m->w.height)
				ly += lh;
		}
		i++;
	}
}
