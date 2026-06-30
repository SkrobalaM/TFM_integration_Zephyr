#include <zephyr/kernel.h>
#include <psa/crypto.h>

#define DEMO_ECC_KEY_ID ((psa_key_id_t)0x1000)

psa_status_t generate_private_key(psa_key_id_t *key_id){
	psa_key_attributes_t attr = PSA_KEY_ATTRIBUTES_INIT;
	psa_status_t status;
  	*key_id = PSA_KEY_ID_NULL;
  	psa_set_key_id(&attr, DEMO_ECC_KEY_ID);
  	psa_set_key_lifetime(&attr, PSA_KEY_LIFETIME_PERSISTENT);
  	psa_set_key_usage_flags(&attr, PSA_KEY_USAGE_DERIVE);
  	psa_set_key_algorithm(&attr, PSA_ALG_ECDH);
  	psa_set_key_type(&attr, PSA_KEY_TYPE_ECC_KEY_PAIR(PSA_ECC_FAMILY_SECP_R1));
  	psa_set_key_bits(&attr, 256);
  	status = psa_generate_key(&attr, key_id);
  	psa_reset_key_attributes(&attr);
  	if (status == PSA_SUCCESS){
  		printk("created ECC private key, id=0x%x\n", (unsigned int)DEMO_ECC_KEY_ID);
  		return PSA_SUCCESS;
  	}
  	if (status == PSA_ERROR_ALREADY_EXISTS){
  		*key_id = DEMO_ECC_KEY_ID;
  		printk("using existing ECC private key, id=0x%x\n", (unsigned int)DEMO_ECC_KEY_ID);
  		return PSA_SUCCESS;
  	}
  	return status;
}

int main(void)
{
	printk("Hello from none secure world\n");

	psa_status_t status;

	status = psa_crypto_init();
		if (status != PSA_SUCCESS) {
			printk("psa_crypto_init failed: %d\n", status);
			return 0;
		}
	printk("PSA Crypto init OK\n");

	psa_key_id_t key_id;
	status = generate_private_key(&key_id);
  	if (status != PSA_SUCCESS){
  		printk("generate_private_key failed: %d\n", status);
  		return 0;
 	}

 	printk("key_id=0x%x\n", (unsigned int)key_id);


 	uint8_t public_key[65];
  	size_t public_key_len = 0;

 	status = psa_export_public_key(key_id, public_key, sizeof(public_key), &public_key_len);
	if (status != PSA_SUCCESS){
		printk("exporting public key failed: %d\n", status);
		return 0;
	}
	printk("public key (%u bytes): ", (unsigned int)public_key_len);
	for (size_t i = 0; i < public_key_len; i++) {
  		printk("%02x", public_key[i]);
	}
	printk("\n");


	return 1;
}