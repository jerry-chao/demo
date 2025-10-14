import 'package:json_annotation/json_annotation.dart';

part 'car.g.dart';

@JsonSerializable()
class Car {
  final String id;
  final String brand;
  final String model;
  final int year;
  final String color;
  final String fuelType;
  final double engineSize;
  final int mileage;
  final String transmission;
  final double price;
  final String condition;
  final String? imageUrl;
  final String? description;
  final List<String> features;
  final DateTime createdAt;
  final DateTime updatedAt;
  
  // Car control properties (inspired by the original car controller app)
  final bool isEngineOn;
  final double speed;
  final double fuelLevel;
  final double temperature;
  final bool isLocked;
  final bool lightsOn;
  final bool airConditioningOn;
  final double airConditioningTemp;
  final String currentGear;
  final double batteryLevel;
  final bool alarmOn;
  final bool gpsOn;
  
  const Car({
    required this.id,
    required this.brand,
    required this.model,
    required this.year,
    required this.color,
    required this.fuelType,
    required this.engineSize,
    required this.mileage,
    required this.transmission,
    required this.price,
    required this.condition,
    this.imageUrl,
    this.description,
    this.features = const [],
    required this.createdAt,
    required this.updatedAt,
    this.isEngineOn = false,
    this.speed = 0.0,
    this.fuelLevel = 100.0,
    this.temperature = 20.0,
    this.isLocked = true,
    this.lightsOn = false,
    this.airConditioningOn = false,
    this.airConditioningTemp = 22.0,
    this.currentGear = 'P',
    this.batteryLevel = 100.0,
    this.alarmOn = false,
    this.gpsOn = true,
  });

  factory Car.fromJson(Map<String, dynamic> json) => _$CarFromJson(json);
  
  Map<String, dynamic> toJson() => _$CarToJson(this);

  Car copyWith({
    String? id,
    String? brand,
    String? model,
    int? year,
    String? color,
    String? fuelType,
    double? engineSize,
    int? mileage,
    String? transmission,
    double? price,
    String? condition,
    String? imageUrl,
    String? description,
    List<String>? features,
    DateTime? createdAt,
    DateTime? updatedAt,
    bool? isEngineOn,
    double? speed,
    double? fuelLevel,
    double? temperature,
    bool? isLocked,
    bool? lightsOn,
    bool? airConditioningOn,
    double? airConditioningTemp,
    String? currentGear,
    double? batteryLevel,
    bool? alarmOn,
    bool? gpsOn,
  }) {
    return Car(
      id: id ?? this.id,
      brand: brand ?? this.brand,
      model: model ?? this.model,
      year: year ?? this.year,
      color: color ?? this.color,
      fuelType: fuelType ?? this.fuelType,
      engineSize: engineSize ?? this.engineSize,
      mileage: mileage ?? this.mileage,
      transmission: transmission ?? this.transmission,
      price: price ?? this.price,
      condition: condition ?? this.condition,
      imageUrl: imageUrl ?? this.imageUrl,
      description: description ?? this.description,
      features: features ?? this.features,
      createdAt: createdAt ?? this.createdAt,
      updatedAt: updatedAt ?? this.updatedAt,
      isEngineOn: isEngineOn ?? this.isEngineOn,
      speed: speed ?? this.speed,
      fuelLevel: fuelLevel ?? this.fuelLevel,
      temperature: temperature ?? this.temperature,
      isLocked: isLocked ?? this.isLocked,
      lightsOn: lightsOn ?? this.lightsOn,
      airConditioningOn: airConditioningOn ?? this.airConditioningOn,
      airConditioningTemp: airConditioningTemp ?? this.airConditioningTemp,
      currentGear: currentGear ?? this.currentGear,
      batteryLevel: batteryLevel ?? this.batteryLevel,
      alarmOn: alarmOn ?? this.alarmOn,
      gpsOn: gpsOn ?? this.gpsOn,
    );
  }

  @override
  bool operator ==(Object other) =>
      identical(this, other) ||
      other is Car && runtimeType == other.runtimeType && id == other.id;

  @override
  int get hashCode => id.hashCode;

  @override
  String toString() {
    return 'Car{id: $id, brand: $brand, model: $model, year: $year, color: $color}';
  }

  // Helper methods
  String get fullName => '$year $brand $model';
  
  bool get isElectric => fuelType.toLowerCase() == 'electric';
  
  bool get isHybrid => fuelType.toLowerCase() == 'hybrid';
  
  bool get isGasoline => fuelType.toLowerCase() == 'gasoline' || fuelType.toLowerCase() == 'petrol';
  
  bool get isDiesel => fuelType.toLowerCase() == 'diesel';
  
  String get fuelLevelString => '${fuelLevel.toStringAsFixed(1)}%';
  
  String get temperatureString => '${temperature.toStringAsFixed(1)}°C';
  
  String get speedString => '${speed.toStringAsFixed(0)} km/h';
  
  String get batteryLevelString => '${batteryLevel.toStringAsFixed(1)}%';
  
  String get priceString => '\$${price.toStringAsFixed(2)}';
  
  bool get needsMaintenance => mileage > 100000 || (DateTime.now().year - year) > 10;
  
  String get conditionColor {
    switch (condition.toLowerCase()) {
      case 'excellent':
        return '#4CAF50';
      case 'good':
        return '#8BC34A';
      case 'fair':
        return '#FF9800';
      case 'poor':
        return '#F44336';
      default:
        return '#9E9E9E';
    }
  }
}

// Enums for better type safety
enum FuelType { gasoline, diesel, electric, hybrid }

enum Transmission { manual, automatic, cvt }

enum CarCondition { excellent, good, fair, poor }

enum Gear { park, reverse, neutral, drive, sport }

// Extension methods for enums
extension FuelTypeExtension on FuelType {
  String get displayName {
    switch (this) {
      case FuelType.gasoline:
        return 'Gasoline';
      case FuelType.diesel:
        return 'Diesel';
      case FuelType.electric:
        return 'Electric';
      case FuelType.hybrid:
        return 'Hybrid';
    }
  }
}

extension TransmissionExtension on Transmission {
  String get displayName {
    switch (this) {
      case Transmission.manual:
        return 'Manual';
      case Transmission.automatic:
        return 'Automatic';
      case Transmission.cvt:
        return 'CVT';
    }
  }
}

extension CarConditionExtension on CarCondition {
  String get displayName {
    switch (this) {
      case CarCondition.excellent:
        return 'Excellent';
      case CarCondition.good:
        return 'Good';
      case CarCondition.fair:
        return 'Fair';
      case CarCondition.poor:
        return 'Poor';
    }
  }
}

extension GearExtension on Gear {
  String get displayName {
    switch (this) {
      case Gear.park:
        return 'P';
      case Gear.reverse:
        return 'R';
      case Gear.neutral:
        return 'N';
      case Gear.drive:
        return 'D';
      case Gear.sport:
        return 'S';
    }
  }
}