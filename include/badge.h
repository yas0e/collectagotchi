#ifndef BADGE_H
# define BADGE_H

# include <stdint.h>
# include <stdbool.h>
# include <stddef.h>
# include "panel.h"
# include "ui.h"

# define MAX_VISIBLE 32

// The longest pause between the three taps of a triple tap
# define TRIPLE_GAP_US 1500000

// How long an on-screen note stays up, and how often BATTERY LOW comes back
# define NOTE_US 1200000
# define LOW_NOTE_US 30000000

# define BLE_ON_US 60000000

// How long a prize screen stays up
# define PRIZE_MS 5000

# define WIPE_ARM_US 1000000
# define WIPE_HOLD_S 5

// The start screen stays up this long before the badge goes back to sleep
# define BOX_AWAKE_US 30000000
# define BOX_BLINK_US 500000

// The backlight while asleep, of 255, and how long the sleepy screen stays
// up after going to sleep and after a press while asleep
# define SLEEPY_BL 25
# define SLEEPY_FIRST_US 10000000
# define SLEEPY_PEEK_US 6000000

// When the last tap of a possible triple tap came, and how many there are
typedef struct s_taps
{
	int64_t	mark;
	int		count;
}	t_taps;

typedef struct s_badge
{
	uint32_t	unlocked;
	uint8_t		creature;
	int			total;
	int			morse_prize;
	int			ble_prize;
	int64_t		now;
	int			slot;
	int			frame;
	int			fb_cur;
	int64_t		frame_mark;
	bool		dirty;
	t_note		note;
	int64_t		note_until;
	int64_t		low_note_at;
	bool		ble_started;
	int64_t		ble_until;
	t_taps		left;
	t_taps		right;
	int64_t		inside_mark;
}	t_badge;

// identity.c
uint32_t	identity_board_hash(void);
void		identity_board_id(char *out, size_t size);

// store.c
uint32_t	store_load_unlocked(void);
void		store_save_unlocked(uint32_t unlocked);
bool		store_intro_seen(void);
void		store_mark_intro_seen(void);
void		store_erase(void);

// slot.c
bool		slot_is_custom(int slot);
const char	*slot_label(int slot);
int			slot_frames(int slot);
int			slot_frame_ms(int slot);
bool		slot_read(int slot, int frame, uint16_t *buf);

// collection.c
int			collection_total(const t_badge *badge);
int			collection_next(const t_badge *badge, int from);
bool		collection_unlock(t_badge *badge, int index);
void		collection_show_prize(t_badge *badge, int index, const t_note *how);

// reveal.c, box.c, wipe.c, sleepy.c
void		reveal_splash(void);
void		reveal(int pick);
void		box_gate(void);
void		wipe_hold(void);
void		sleepy(int slot, int frame, bool radio_up);

// play.c
void		play(t_badge *badge);
void		play_taps(t_badge *badge, t_btn_event ev);
void		play_switch_to(t_badge *badge, int slot, int64_t mark);
void		play_cycle(t_badge *badge);
void		play_combo(t_badge *badge, t_btn_event ev);
void		play_meeting(t_badge *badge);
void		play_say(t_badge *badge, const char *line1, const char *line2);
void		play_timers(t_badge *badge);
void		play_show(t_badge *badge);

#endif
