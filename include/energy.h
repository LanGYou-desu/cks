#ifndef ENERGY_H
#define ENERGY_H

int energy_monitor(int *flag, ROHEAD *rohp);
void draw_energy_monitor(ROHEAD *rohp);
void draw_none_robot(void);
void charge(ROHEAD *rohp);
void show_energy(int x, int y, ROHEAD *rohp, int type);
void show_item(int x, int y, int type);

#endif
