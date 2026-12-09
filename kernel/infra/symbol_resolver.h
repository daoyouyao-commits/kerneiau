#ifndef __KSU_SYMBOL_RESOLVER_H
#define __KSU_SYMBOL_RESOLVER_H

#include <linux/types.h>

void *ksu_resolve_symbol_for_functable_hook(const char *symbol_name);

/*
 * vivo-patch 保留了这两个符号的对外可见性：kernel/feature/selinux_hide.c、
 * module_blacklist.c、hook/lsm_hook.c 有十余处直接调用，supercall/dispatch.c
 * 还依赖批量查询。dev 把它们收成 static，这里恢复成全局声明，
 * 实现侧同步去掉 static 即可，语义不变。
 */
unsigned long find_kernel_symbol_exact(const char *symbol_name);
int ksu_lookup_kernel_symbols(const char *const *names, unsigned long *addrs, u32 count);
void ksu_init_symbol_resolver();

#endif
