#include "client.h"

Client::Client(std::string id, Server& server)
	:server(&server), id(id)
{
	crypto::generate_key(public_key, private_key);
}

std::string Client::get_id() const
{
	return id;
}

std::string Client::get_publickey() const
{
	return public_key;
}

double Client::get_wallet() const
{
	return server->get_wallet(id);
}

std::string Client::sign(std::string txt) const
{
	return crypto::signMessage(private_key, txt);
}

bool Client::transfer_money(std::string receiver, double value)
{
	std::string trx = id + '-' + receiver + '-' + std::to_string(value);
	std::string signature = sign(trx);
	return server->add_pending_trx(trx, signature);
}

size_t Client::generate_nonce()
{
	static std::random_device rd;
	static std::mt19937 gen(rd());
	static std::uniform_int_distribution<size_t> dis(0, SIZE_MAX);
	return dis(gen);
}

