#ifndef __XR_SENSOR_COMMON__
#define __XR_SENSOR_COMMON__

#ifdef __cplusplus
struct xr_sensor_id {
	uint32_t val;

	xr_sensor_id() : val(0) {}
	xr_sensor_id(uint32_t v) : val(v) {}
	xr_sensor_id(const xr_sensor_id& other) : val(other.val) {}
	bool operator==(const xr_sensor_id& rhs) const { return val == rhs.val; }
};
using XRSensorID = xr_sensor_id;

template <>
class std::hash<XRSensorID> {
   public:
    size_t operator()(const XRSensorID& rhs) const {
        return std::hash<uint32_t>()(rhs.val);
    }
};

#else
struct xr_sensor_id {
	uint32_t val;
};
#endif

#endif
