#include <zephyr/kernel.h>
#include <psa/client.h>
#include <psa_manifest/sid.h>

#define IN_BUFFER_SIZE 64
#define OUT_BUFFER_SIZE 64

int main(void)
{
	char request[] = "Ping";
	char response[OUT_BUFFER_SIZE];
	int in_vector_size = 1;
	int out_vector_size = 1;

	psa_invec in_vec[] = {
		{
			.base = request,
			.len = sizeof(request)
		},
	};

	psa_outvec out_vec[] = {
		{
			.base = response,
			.len = sizeof(response)
		},
	};
	psa_handle_t handle;
	psa_status_t status;

	

	handle = psa_connect(TFM_S_NS_SERVICE_SID, TFM_S_NS_SERVICE_VERSION);

	printk("none secure : Sending %s to secure\n", request);
	status = psa_call(handle, PSA_IPC_CALL, in_vec, in_vector_size, out_vec, out_vector_size);
	psa_close(handle);

	printk("none secure: Response from secure -> %s\n", response);
	return 1;
}
