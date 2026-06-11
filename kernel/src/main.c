#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <limine.h>
#include <flanterm.h>
#include <flanterm_backends/fb.h>

__attribute__((used, section(".limine_requests")))
static volatile uint64_t limine_base_revision[] = LIMINE_BASE_REVISION(6);


__attribute__((used, section(".limine_requests")))
static volatile struct limine_framebuffer_request framebuffer_request = {
    .id = LIMINE_FRAMEBUFFER_REQUEST_ID,
    .revision = 0
};

__attribute__((used, section(".limine_requests")))
static volatile struct limine_flanterm_fb_init_params_request flanterm_request = {
    .id = LIMINE_FLANTERM_FB_INIT_PARAMS_REQUEST_ID,
    .revision = 0
};

__attribute__((used, section(".limine_requests_start")))
static volatile uint64_t limine_requests_start_marker[] = LIMINE_REQUESTS_START_MARKER;

__attribute__((used, section(".limine_requests_end")))
static volatile uint64_t limine_requests_end_marker[] = LIMINE_REQUESTS_END_MARKER;

static struct flanterm_context *terminal_context;

static void hcf(void) {
    for (;;) {
#if defined (__x86_64__)
        asm ("hlt");
#elif defined (__aarch64__)
        asm ("wfi");
#else
        #error "Unsupported ARCH"
#endif
    }
}

void kmain(void) {
    if (LIMINE_BASE_REVISION_SUPPORTED(limine_base_revision) == false) {
        hcf();
    }

    if (framebuffer_request.response == NULL
     || framebuffer_request.response->framebuffer_count < 1
     || flanterm_request.response == NULL
     || flanterm_request.response->entry_count < 1) {
        hcf();
    }

    struct limine_framebuffer *framebuffer = framebuffer_request.response->framebuffers[0];
    struct limine_flanterm_fb_init_params *flanterm_params = flanterm_request.response->entries[0];

    terminal_context = flanterm_fb_init(
        NULL,
        NULL,
        framebuffer->address,
        framebuffer->width,
        framebuffer->height,
        framebuffer->pitch,
        framebuffer->red_mask_size,
        framebuffer->red_mask_shift,
        framebuffer->green_mask_size,
        framebuffer->green_mask_shift,
        framebuffer->blue_mask_size,
        framebuffer->blue_mask_shift,
        flanterm_params->canvas,
        flanterm_params->ansi_colours,
        flanterm_params->ansi_bright_colours,
        &flanterm_params->default_bg,
        &flanterm_params->default_fg,
        &flanterm_params->default_bg_bright,
        &flanterm_params->default_fg_bright,
        flanterm_params->font,
        flanterm_params->font_width,
        flanterm_params->font_height,
        flanterm_params->font_spacing,
        flanterm_params->font_scale_x,
        flanterm_params->font_scale_y,
        flanterm_params->margin,
        flanterm_params->rotation
    );

    if (terminal_context == NULL) {
        hcf();
    }

    const char boot_message[] = "PizDOS booted with Flanterm\n";
    flanterm_write(terminal_context, boot_message, sizeof(boot_message) - 1);

    hcf();
}