// GENERATED CODE - DO NOT MODIFY BY HAND

part of 'car.dart';

// **************************************************************************
// JsonSerializableGenerator
// **************************************************************************

Car _$CarFromJson(Map<String, dynamic> json) => Car(
      id: json['id'] as String,
      brand: json['brand'] as String,
      model: json['model'] as String,
      year: (json['year'] as num).toInt(),
      color: json['color'] as String,
      fuelType: json['fuelType'] as String,
      engineSize: (json['engineSize'] as num).toDouble(),
      mileage: (json['mileage'] as num).toInt(),
      transmission: json['transmission'] as String,
      price: (json['price'] as num).toDouble(),
      condition: json['condition'] as String,
      imageUrl: json['imageUrl'] as String?,
      description: json['description'] as String?,
      features: (json['features'] as List<dynamic>?)
              ?.map((e) => e as String)
              .toList() ??
          const [],
      createdAt: DateTime.parse(json['createdAt'] as String),
      updatedAt: DateTime.parse(json['updatedAt'] as String),
      isEngineOn: json['isEngineOn'] as bool? ?? false,
      speed: (json['speed'] as num?)?.toDouble() ?? 0.0,
      fuelLevel: (json['fuelLevel'] as num?)?.toDouble() ?? 100.0,
      temperature: (json['temperature'] as num?)?.toDouble() ?? 20.0,
      isLocked: json['isLocked'] as bool? ?? true,
      lightsOn: json['lightsOn'] as bool? ?? false,
      airConditioningOn: json['airConditioningOn'] as bool? ?? false,
      airConditioningTemp:
          (json['airConditioningTemp'] as num?)?.toDouble() ?? 22.0,
      currentGear: json['currentGear'] as String? ?? 'P',
      batteryLevel: (json['batteryLevel'] as num?)?.toDouble() ?? 100.0,
      alarmOn: json['alarmOn'] as bool? ?? false,
      gpsOn: json['gpsOn'] as bool? ?? true,
    );

Map<String, dynamic> _$CarToJson(Car instance) => <String, dynamic>{
      'id': instance.id,
      'brand': instance.brand,
      'model': instance.model,
      'year': instance.year,
      'color': instance.color,
      'fuelType': instance.fuelType,
      'engineSize': instance.engineSize,
      'mileage': instance.mileage,
      'transmission': instance.transmission,
      'price': instance.price,
      'condition': instance.condition,
      'imageUrl': instance.imageUrl,
      'description': instance.description,
      'features': instance.features,
      'createdAt': instance.createdAt.toIso8601String(),
      'updatedAt': instance.updatedAt.toIso8601String(),
      'isEngineOn': instance.isEngineOn,
      'speed': instance.speed,
      'fuelLevel': instance.fuelLevel,
      'temperature': instance.temperature,
      'isLocked': instance.isLocked,
      'lightsOn': instance.lightsOn,
      'airConditioningOn': instance.airConditioningOn,
      'airConditioningTemp': instance.airConditioningTemp,
      'currentGear': instance.currentGear,
      'batteryLevel': instance.batteryLevel,
      'alarmOn': instance.alarmOn,
      'gpsOn': instance.gpsOn,
    };
