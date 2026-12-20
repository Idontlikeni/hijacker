#include "pipewire/context.h"
#include "pipewire/core.h"
#include "pipewire/main-loop.h"
#include "pipewire/proxy.h"
#include "pipewire/version.h"
#include <stdio.h>
#include <pipewire/pipewire.h>
static void registry_event_global(void *data, uint32_t id,
								uint32_t permissions, const char *type, uint32_t version,
								const struct spa_dict *props)
{
	printf("object: id:%u type:%s/%d\n", id, type, version);
}

static const struct pw_registry_events registry_events = {
	PW_VERSION_REGISTRY_EVENTS, // You can do this??
	.global = registry_event_global, // what the fuck is this?
};

int main(int argc, char *argv[]) {
	struct pw_main_loop *loop;
	struct pw_context *context;
	struct pw_core *core;
	struct pw_registry *registry;
	struct spa_hook registry_listener;

	pw_init(&argc, &argv);

	loop = pw_main_loop_new(NULL /* properties */);
	context = pw_context_new(pw_main_loop_get_loop(loop), 
														NULL /* properties */, 
														0		 /* user_data size*/);

	core = pw_context_connect(context, // This is proxy
														NULL	/* properties */, 
														0			/* user_data size */);

	registry = pw_core_get_registry(core, PW_VERSION_REGISTRY, 0 /* user_data size */); // and this is proxy
																																											// Everything is proxy ig

	spa_zero(registry_listener); // Fill the address of registry_listener with 0's
	pw_registry_add_listener(registry, &registry_listener, &registry_events, NULL);

	pw_main_loop_run(loop);

	pw_proxy_destroy((struct pw_proxy*)registry);
	pw_core_disconnect(core);
	pw_context_destroy(context);
	pw_main_loop_destroy(loop);

	// fprintf(stdout, "Compiled with libpipewire %s\n"
	// 								"Linked with libpipewire %s\n",
	// 								pw_get_headers_version(),
	// 								pw_get_library_version());
	return 0;
}
