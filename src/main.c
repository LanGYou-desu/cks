#include <allfunc.h>

char current_user[20] = "сн©м";
int report_count = 0;
long sim_total_steps = 0;
long sim_total_dist = 0;
int sim_charge_events = 0;
int sim_speed_level = 1;

int main(void)
{
    int flag = 0;
    int running = 1;
    int robonum = 2;
    int item[3] = {2, 2, 2};
    ROHEAD *rohp = NULL;
    SHHEAD *shhp = NULL;

    srand((unsigned int)time(NULL));

    init_map();
    wms_init();
    rohp = init_robolist(robonum);
    rohp = create_robolist(rohp);
    shhp = init_shelflist();
    shhp = create_shelflist(shhp, item);

    SetSVGA64k();
    mouse_init();

    while (running)
    {
        switch (flag)
        {
            case 0:  welcome(&flag); break;
            case 1:  login(&flag); break;
            case 2:  user_register(&flag); break;
            case 3:  main_menu(&flag, &robonum, item); break;
            case 4:  robo_menu(&flag, &robonum, &rohp); break;
            case 5:  item_menu(&flag, item, &shhp); break;
            case 6:  energy_monitor(&flag, rohp); break;
            case 7:  mock_menu(&flag, &robonum, item, rohp, shhp); break;
            case 8:  auto_out(&flag, item, rohp, shhp); break;
            case 9:  auto_in(&flag, item, rohp, shhp); break;
            case 10: map_preview(&flag); break;
            case 11: introduction(&flag); break;
            case 12: mock_handin(&flag, item); break;
            case 13: mock_handout(&flag, item); break;
            case 14: report_menu(&flag); break;
            case 15: wms_order_menu(&flag, item, rohp, shhp); break;
            case 16: wms_bench_menu(&flag, item); break;
            default: flag = 3; break;
        }
        delay(16);
    }
    return 0;
}
