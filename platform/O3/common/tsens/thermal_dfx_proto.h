/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */
#ifndef __THERMAL_DFX_PROTO_H__
#define __THERMAL_DFX_PROTO_H__

#define THERMAL_DFX_RESOLUTION_PER_CELSIUS	10
#define THERMAL_DFX_VERSION_BIT		10
#define THERMAL_DFX_VERSION_MAX		1021
#define THERMAL_DFX_VERSION(x)		((x) & ((1 << THERMAL_DFX_VERSION_BIT) - 1))
#define BIT64_TO_BIT32(x, low, bits) \
	((unsigned int)(((unsigned long long)(x) >> (low)) & ((1ULL << (bits)) - 1)))

struct thermal_dfx_proto_header {
	unsigned int version;
	unsigned int nxt_wr_pos;
	unsigned int nxt_rd_pos;
	unsigned int size;
	unsigned long long consum_timestamp;
};

struct thermal_dfx_proto_data {
	volatile unsigned int ver_timestamp0;
	volatile unsigned int ver_timestamp1;
	volatile unsigned int ver_timestamp2;
	volatile unsigned int ver_id_temp;
	volatile unsigned int ver_pri_data;
};

struct thermal_dfx_data {
	short temp;
	unsigned short zone_id;
	unsigned int pri_data;
	unsigned long long timestamp;
} __attribute__((packed));

__attribute__((__unused__)) static unsigned int to_ver_timestamp0(unsigned int version, unsigned long long timestamp)
{
	unsigned int bits = 32 - THERMAL_DFX_VERSION_BIT;

	return BIT64_TO_BIT32(timestamp, 42, bits) | (THERMAL_DFX_VERSION(version) << bits);
}

__attribute__((__unused__)) static unsigned int to_ver_timestamp1(unsigned int version, unsigned long long timestamp)
{
	unsigned int bits = 32 - THERMAL_DFX_VERSION_BIT;

	return BIT64_TO_BIT32(timestamp, 20, bits) | (version << bits);
}

__attribute__((__unused__)) static unsigned int to_ver_timestamp2(unsigned int version, unsigned long long timestamp)
{
	unsigned int bits = 32 - THERMAL_DFX_VERSION_BIT;

	return BIT64_TO_BIT32(timestamp, 0, 20) | (version << bits);
}

__attribute__((__unused__)) static unsigned int to_ver_id_temp(unsigned int version, unsigned int id, short temp)
{
	unsigned int bits = 32 - THERMAL_DFX_VERSION_BIT;

	return (temp & ((1 << 17) - 1)) |
		((id & ((1 << 5) - 1)) << 17) |
		(THERMAL_DFX_VERSION(version) << bits);
}

__attribute__((__unused__)) static unsigned int to_ver_pri_data(unsigned int version, unsigned int pri_data)
{
	unsigned int bits = 32 - THERMAL_DFX_VERSION_BIT;

	return (pri_data & ((1 << 22) - 1)) | (THERMAL_DFX_VERSION(version) << bits);
}

static unsigned long long to_dfx_data_timestamp(unsigned int ver_timestamp0, unsigned int ver_timestamp1,
						unsigned int ver_timestamp2)
{
	unsigned long long timestamp = 0;
	unsigned int bits = 32 - THERMAL_DFX_VERSION_BIT;

	timestamp |= (((unsigned long long)(ver_timestamp0) & ((1ull << bits) - 1)) << 42);
	timestamp |= (((unsigned long long)(ver_timestamp1) & ((1ull << bits) - 1)) << 20);
	timestamp |= ((unsigned long long)(ver_timestamp2) & ((1ull << bits) - 1));

	return timestamp;
}

static unsigned short to_dfx_data_id(unsigned int ver_id_temp)
{
	return ((ver_id_temp >> 17) & ((1 << 5) - 1));
}

static short to_dfx_data_temp(unsigned int ver_id_temp)
{
	return (short)(ver_id_temp & ((1 << 17) - 1));
}

static unsigned int to_dfx_data_pri_data(unsigned int ver_pri_data)
{
	return (ver_pri_data & ((1 << 22) - 1));
}

__attribute__((__unused__)) static void thermal_dfx_proto_produce(struct thermal_dfx_proto_header *header,
	struct thermal_dfx_proto_data *buf, const struct thermal_dfx_data *data)
{
	struct thermal_dfx_proto_data *dest = &buf[header->nxt_wr_pos];

	dest->ver_id_temp = to_ver_id_temp(header->version, data->zone_id, (short)(data->temp));
	dest->ver_timestamp0 = to_ver_timestamp0(header->version, data->timestamp);
	dest->ver_timestamp1 = to_ver_timestamp1(header->version, data->timestamp);
	dest->ver_timestamp2 = to_ver_timestamp2(header->version, data->timestamp);
	dest->ver_pri_data = to_ver_pri_data(header->version, data->pri_data);

	header->version = (header->version + 1) % THERMAL_DFX_VERSION_MAX;
	header->nxt_wr_pos = (header->nxt_wr_pos + 1) % header->size;
}

static unsigned char thermal_dfx_proto_data_valid(const struct thermal_dfx_proto_data *data, struct thermal_dfx_data *out)
{
	unsigned int version0, version1, version2, version3, version4;
	unsigned int bits = 32 - THERMAL_DFX_VERSION_BIT;
	unsigned int ver_timestamp0, ver_timestamp1, ver_timestamp2;
	unsigned int ver_id_temp, ver_pri_data;

	ver_timestamp0 = data->ver_timestamp0;
	ver_timestamp1 = data->ver_timestamp1;
	ver_timestamp2 = data->ver_timestamp2;
	ver_id_temp = data->ver_id_temp;
	ver_pri_data = data->ver_pri_data;

	version0 = ver_timestamp0 >> bits;
	version1 = ver_timestamp1 >> bits;
	version2 = ver_timestamp2 >> bits;
	version3 = ver_id_temp >> bits;
	version4 = ver_pri_data >> bits;

	if (!(version0 == version1 && version1 == version2 && version2 == version3 && version3 == version4))
		return 0;

	out->timestamp = to_dfx_data_timestamp(ver_timestamp0, ver_timestamp1, ver_timestamp2);
	out->zone_id = to_dfx_data_id(ver_id_temp);
	out->temp = to_dfx_data_temp(ver_id_temp);
	out->pri_data = to_dfx_data_pri_data(ver_pri_data);
	return 1;
}

static void thermal_dfx_proto_consume(struct thermal_dfx_proto_header *header, struct thermal_dfx_proto_data *buf,
	void (*cb)(unsigned int idx, struct thermal_dfx_data *data), unsigned int size)
{
	unsigned int i;
	unsigned int cur_pos;
	struct thermal_dfx_data data;

	size = size > header->size ? header->size : size;

	for (i = 0; i < size; i++) {
		cur_pos = header->nxt_rd_pos;

		if (!thermal_dfx_proto_data_valid(&buf[cur_pos], &data))
			break;

		if (data.timestamp <= header->consum_timestamp)
			return;

		header->consum_timestamp = data.timestamp;
		header->nxt_rd_pos = (cur_pos + 1) % header->size;

		cb(i, &data);
	}
}

#endif
