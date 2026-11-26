// MIUI ADD: Performance_TurboSched
#ifdef CONFIG_MI_GROUP_ASSIST

#ifndef MI_GROUP_H
#define MI_GROUP_H

#include <linux/mi_sched.h>

void init_ravg_info(struct mi_task_struct *);
void mi_group_ref_dec(struct mi_group *grp, struct mi_task_struct *mi_tsk);
void destory_ls_group(struct ls_group *grp);
struct mi_group *find_add_mi_group_by_user(struct mi_user_struct *);
struct mi_group *find_mi_group_by_task(struct task_struct *,struct mi_task_struct *);

void free_mi_default_group(struct mi_default_group *);
struct mi_default_group *create_mi_default_group(struct user_struct *);

void mi_ls_group_dec(struct ls_group *grp);
struct ls_group *find_ls_grp_by_task(struct mi_task_struct *mi_tsk);
int thread_change_ls_group_auto(struct task_struct *);

void init_mi_group(void);
void exit_mi_group(void);
#endif
#endif
// END Performance_TurboSched