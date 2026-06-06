#include "server.h"

std::vector<std::string> pending_trxs;

Server::Server(){}

std::shared_ptr<Client> Server::add_client(std::string id)
{
	static std::random_device rd;
	static std::mt19937 gen(rd());
	static std::uniform_int_distribution dis(1000, 9999);

	std::string new_id = id;

	auto id_exists = [&](const std::string& target) -> bool {
		for (auto& client : clients)
		{
			if (client.first->get_id() == target)
				return true;
		}
		return false;
		};
	while (id_exists(new_id))
	{
		new_id = id + std::to_string(dis(gen));
	}

	std::shared_ptr<Client> new_client = std::make_shared<Client>(new_id, *this);
	clients[new_client] = 5.0;
	return new_client;
}

std::shared_ptr<Client> Server::get_client(std::string id) const
{
	for (auto& client : clients)
	{
		if (client.first->get_id() == id)
			return client.first;
	}
	return nullptr;
}

double Server::get_wallet(std::string id) const
{
	for (auto& client : clients)
	{
		if (client.first->get_id() == id)
			return client.second;
	}
	return 0;
}

bool Server::parse_trx(const std::string& trx, std::string& sender, std::string& receiver, double& value)
{
	size_t start = 0;
	std::vector<std::string> parts;
	parts.reserve(3);
	while (start <= trx.size())
	{
		size_t pos = trx.find('-', start);
		std::string sub = trx.substr(start, pos == std::string::npos? std::string::npos : pos - start);
		parts.emplace_back(sub);
		if (pos == std::string::npos)
			break;
		start = pos + 1;
	}
	if (parts.size() == 3)
	{
		sender = parts[0];
		receiver = parts[1];
		value = std::stod(parts[2]);
		return true;
	}
	else
	{
		throw std::runtime_error("geshibudui");
		return false;
	}
}

bool Server::add_pending_trx(std::string trx, std::string signature) 
{
	std::string sender, reciever;
	double value;
	bool can_add = parse_trx(trx, sender, reciever, value);
	if (can_add)
	{
		if (get_client(reciever) == nullptr)
			return false;
		std::shared_ptr<Client> client_ptr = get_client(sender);
		bool authentic = crypto::verifySignature(client_ptr->get_publickey(), trx, signature);
		bool enough = client_ptr->get_wallet() >= value;
		if (authentic && enough)
		{
			pending_trxs.emplace_back(trx);
			return true;
		}
	}
	return false;
}

size_t Server::mine()
{
	std::string text;
	for (auto& trx : pending_trxs)
	{
		text += trx;
	}
	std::string final;
	bool finded = false;
	while (not finded)
	{
		for (auto& client : clients)
		{
			size_t nonce = client.first->generate_nonce();
			final = text + std::to_string(nonce);
			std::string hash{ crypto::sha256(final) };
			if (hash.substr(0, 10).find("000")!=std::string::npos)
			{
				finded = true;
				client.second += 6.5;
				for (const auto& trx : pending_trxs)
				{
					std::string sender, receiver;
					double value;
					parse_trx(trx, sender, receiver, value);
					clients[get_client(sender)] -= value;
					clients[get_client(receiver)] += value;
				}
				pending_trxs.clear();
				std::cout << client.first->get_id() << std::endl;
				return nonce;
			}
		}
	}
	return 0;
}

void  show_pending_transactions()
{
	std::cout << std::string(20, '*') << std::endl;
	for (const auto& trx : pending_trxs)
		std::cout << trx << std::endl;
	std::cout << std::string(20, '*') << std::endl;
}