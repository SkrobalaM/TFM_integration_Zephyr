#include <stdio.h>
#include <stdint.h>

#include "psa/service.h"
#include "psa_manifest/tfm_s_ns_service.h"

#define IN_BUFFER_SIZE 64
#define OUT_BUFFER_SIZE 64

static psa_status_t service_echo(psa_msg_t *msg)
{
	char call[IN_BUFFER_SIZE];
	
	psa_read(msg->handle, 0, call, msg->in_size[0]);

	printf("secure : Received from none secure -> %s\r\n", call);

	char response[] = "Pong";

	printf("secure : Sending %s to none secure\r\n", response);
	psa_write(msg->handle, 0, response, sizeof(response));

	return PSA_SUCCESS;
}

static void service_handle_signal(psa_signal_t signal)
{
	psa_msg_t msg;
	psa_status_t status;

	status = psa_get(signal, &msg);
	switch (msg.type) {
	case PSA_IPC_CONNECT:
		psa_reply(msg.handle, PSA_SUCCESS);
		break;
	case PSA_IPC_CALL:
		status = service_echo(&msg);
		psa_reply(msg.handle, status);
		break;
	case PSA_IPC_DISCONNECT:
		psa_reply(msg.handle, PSA_SUCCESS);
		break;
	default:
		psa_panic();
	}
}

psa_status_t tfm_s_ns_service_req_mngr_init(void)
{
	psa_signal_t signals;

	while (1) {
		signals = psa_wait(PSA_WAIT_ANY, PSA_BLOCK);
		if (signals & TFM_S_NS_SERVICE_SIGNAL) {
			service_handle_signal(TFM_S_NS_SERVICE_SIGNAL);
		} else {
			psa_panic();
		}
	}

	return PSA_ERROR_SERVICE_FAILURE;
}
