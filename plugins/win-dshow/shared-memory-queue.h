#pragma once

#include <stdbool.h>
#include <stdint.h>
#include <wchar.h>

#ifdef __cplusplus
extern "C" {
#endif

struct video_queue;
struct nv12_scale;
typedef struct video_queue video_queue_t;
typedef struct nv12_scale nv12_scale_t;

struct _SECURITY_ATTRIBUTES;

/*
 * Named shared-memory channels. The default DShow channel name and memory
 * layout must remain unchanged for compatibility with existing consumers (the
 * OBS DShow virtual-camera filter and third-party apps). The MF channel is a
 * separate, additive mapping used by the Media Foundation virtual camera.
 */
#define VIDEO_QUEUE_NAME L"OBSVirtualCamVideo"
#define VIDEO_QUEUE_MF_NAME L"OBSVirtualCamMFVideo"

enum queue_state {
	SHARED_QUEUE_STATE_INVALID,
	SHARED_QUEUE_STATE_STARTING,
	SHARED_QUEUE_STATE_READY,
	SHARED_QUEUE_STATE_STOPPING,
};

extern video_queue_t *video_queue_create(uint32_t cx, uint32_t cy, uint64_t interval);

/*
 * Extended creator/opener taking an explicit channel name and (for the creator)
 * optional security attributes. Passing sa = NULL preserves the default
 * security descriptor. video_queue_create()/video_queue_open() delegate to
 * these with VIDEO_QUEUE_NAME and sa = NULL, so existing behavior is unchanged.
 */
extern video_queue_t *video_queue_create_named(const wchar_t *name, uint32_t cx, uint32_t cy, uint64_t interval,
					       struct _SECURITY_ATTRIBUTES *sa);
extern video_queue_t *video_queue_open();
extern video_queue_t *video_queue_open_named(const wchar_t *name);
extern void video_queue_close(video_queue_t *vq);

extern void video_queue_get_info(video_queue_t *vq, uint32_t *cx, uint32_t *cy, uint64_t *interval);
extern void video_queue_write(video_queue_t *vq, uint8_t **data, uint32_t *linesize, uint64_t timestamp);
extern enum queue_state video_queue_state(video_queue_t *vq);
extern bool video_queue_read(video_queue_t *vq, nv12_scale_t *scale, void *dst, uint64_t *ts);

#ifdef __cplusplus
}
#endif
