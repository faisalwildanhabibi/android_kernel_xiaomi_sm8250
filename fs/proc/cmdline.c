// SPDX-License-Identifier: GPL-2.0
#include <linux/cred.h>
#include <linux/string.h>
#include <linux/fs.h>
#include <linux/init.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>

static void seq_puts_sanitized_cmdline(struct seq_file *m)
{
	const char *needle = "androidboot.verifiedbootstate=orange";
	const char *match;

	if (current_uid().val < 10000) {
		seq_puts(m, saved_command_line);
		return;
	}
	match = strstr(saved_command_line, needle);
	if (!match) {
		seq_puts(m, saved_command_line);
		return;
	}
	seq_write(m, saved_command_line,
		  (match - saved_command_line) + strlen("androidboot.verifiedbootstate="));
	seq_puts(m, "green");
	seq_puts(m, match + strlen(needle));
}

static int cmdline_proc_show(struct seq_file *m, void *v)
{
	seq_puts_sanitized_cmdline(m);
	seq_putc(m, '\n');
	return 0;
}

static int __init proc_cmdline_init(void)
{
	proc_create_single("cmdline", 0, NULL, cmdline_proc_show);
	return 0;
}
fs_initcall(proc_cmdline_init);
