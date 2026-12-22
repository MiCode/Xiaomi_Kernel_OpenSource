#ifndef TLV320AIC3X_I2C_H
#define TLV320AIC3X_I2C_H
int aic3x_i2c_probe(struct i2c_client *i2c,const struct i2c_device_id *id);
void aic3x_i2c_remove(struct i2c_client *i2c);
#endif
