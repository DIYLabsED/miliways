#include <enet/enet.h>
#include <stdlib.h>
#include <time.h>

#include "server/server_state.h"
#include "shared/log.h"
#include "shared/arg.h"
#include "shared/consts.h"


void read_world_args(int argc, char **argv){

	g_server_global.create_new_world = mw_arg_exists(argc, argv, "--create-world") != -1;
	g_server_global.world_seed = (uint64_t)mw_arg_get_ll(argc, argv, "--seed", (long long)time(NULL));
	g_server_global.world_path = mw_arg_get_str(argc, argv, "--path", "default.mww");

	if(g_server_global.create_new_world){
		MW_LOG(MW_LOG_INFO, "Creating world at %s with seed %llu", g_server_global.world_path, g_server_global.world_seed);
	}
	else{
		MW_LOG(MW_LOG_INFO, "Loading existing world at %s", g_server_global.world_path);
	}

}

void read_enet_args(int argc, char **argv){

	if(mw_arg_exists(argc, argv, "--addr") != -1){

		char *addr = mw_arg_get_str(argc, argv, "--addr", "FALLBACK");
		enet_address_set_host(&g_server_global.server_address, addr);
		MW_LOG(MW_LOG_INFO, "Using custom address: %s", addr);

	}
	else{

		g_server_global.server_address.host = ENET_HOST_ANY;
		MW_LOG(MW_LOG_INFO, "No address configured");

	}

	if(mw_arg_exists(argc, argv, "--port") != -1){

		int port = mw_arg_get_ll(argc, argv, "--port", 0);
		g_server_global.server_address.port = port;
		MW_LOG(MW_LOG_INFO, "Using custom port: %d", port);

	}
	else{

		g_server_global.server_address.port = 0;
		MW_LOG(MW_LOG_INFO, "No port configured. Letting OS assign us a port");

	}

	MW_LOG(MW_LOG_INFO, "Parsed ENet args");

}

void start_enet_server(){

	g_server_global.enet_server = enet_host_create(&g_server_global.server_address,		// Addr
												   2,									// Number of clients
												   MW_ENET_MAX_CONNECTIONS,				// Number of channels
												   0,									// Incoming bandwidth
												   0									// Outgoing bandwidth
	);

	if(g_server_global.enet_server == NULL){
		MW_LOG(MW_LOG_ERROR, "ENet server create failed");
		exit(EXIT_FAILURE);
	}

	MW_LOG(MW_LOG_INFO, "Created ENet server.");

}

void mw_state_setup(int argc, char **argv){

	MW_LOG(MW_LOG_INFO, "Starting server setup");

	read_world_args(argc, argv);

	read_enet_args(argc, argv);
	start_enet_server();

	MW_LOG(MW_LOG_INFO, "Server setup finished");
	g_current_state = mw_state_await_connections;

}