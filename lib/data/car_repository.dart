import 'dart:convert';
import 'package:shared_preferences/shared_preferences.dart';
import 'package:uuid/uuid.dart';
import '../models/car.dart';

class CarRepository {
  static const String _carsKey = 'cars_data';
  static const Uuid _uuid = Uuid();

  // Get all cars from local storage
  Future<List<Car>> getAllCars() async {
    try {
      final prefs = await SharedPreferences.getInstance();
      final carsJson = prefs.getString(_carsKey);
      
      if (carsJson == null || carsJson.isEmpty) {
        // Return sample data if no data exists
        final sampleCars = _getSampleCars();
        await _saveCars(sampleCars);
        return sampleCars;
      }
      
      final carsList = jsonDecode(carsJson) as List;
      return carsList.map((carJson) => Car.fromJson(carJson)).toList();
    } catch (e) {
      throw Exception('Failed to load cars: $e');
    }
  }

  // Get a car by ID
  Future<Car?> getCarById(String id) async {
    try {
      final cars = await getAllCars();
      return cars.firstWhere(
        (car) => car.id == id,
        orElse: () => throw Exception('Car not found'),
      );
    } catch (e) {
      return null;
    }
  }

  // Add a new car
  Future<Car> addCar(Car car) async {
    try {
      final cars = await getAllCars();
      final newCar = car.copyWith(
        id: _uuid.v4(),
        createdAt: DateTime.now(),
        updatedAt: DateTime.now(),
      );
      
      cars.add(newCar);
      await _saveCars(cars);
      return newCar;
    } catch (e) {
      throw Exception('Failed to add car: $e');
    }
  }

  // Update an existing car
  Future<Car> updateCar(Car car) async {
    try {
      final cars = await getAllCars();
      final index = cars.indexWhere((c) => c.id == car.id);
      
      if (index == -1) {
        throw Exception('Car not found');
      }
      
      final updatedCar = car.copyWith(updatedAt: DateTime.now());
      cars[index] = updatedCar;
      await _saveCars(cars);
      return updatedCar;
    } catch (e) {
      throw Exception('Failed to update car: $e');
    }
  }

  // Delete a car
  Future<void> deleteCar(String id) async {
    try {
      final cars = await getAllCars();
      cars.removeWhere((car) => car.id == id);
      await _saveCars(cars);
    } catch (e) {
      throw Exception('Failed to delete car: $e');
    }
  }

  // Search cars by query
  Future<List<Car>> searchCars(String query) async {
    try {
      final cars = await getAllCars();
      final lowercaseQuery = query.toLowerCase();
      
      return cars.where((car) {
        return car.brand.toLowerCase().contains(lowercaseQuery) ||
               car.model.toLowerCase().contains(lowercaseQuery) ||
               car.fullName.toLowerCase().contains(lowercaseQuery) ||
               car.color.toLowerCase().contains(lowercaseQuery) ||
               car.fuelType.toLowerCase().contains(lowercaseQuery);
      }).toList();
    } catch (e) {
      throw Exception('Failed to search cars: $e');
    }
  }

  // Filter cars by criteria
  Future<List<Car>> filterCars({
    String? brand,
    String? fuelType,
    double? minPrice,
    double? maxPrice,
    int? minYear,
    int? maxYear,
    String? condition,
  }) async {
    try {
      final cars = await getAllCars();
      
      return cars.where((car) {
        if (brand != null && brand != 'All' && 
            car.brand.toLowerCase() != brand.toLowerCase()) {
          return false;
        }
        
        if (fuelType != null && fuelType != 'All' && 
            car.fuelType.toLowerCase() != fuelType.toLowerCase()) {
          return false;
        }
        
        if (minPrice != null && car.price < minPrice) {
          return false;
        }
        
        if (maxPrice != null && car.price > maxPrice) {
          return false;
        }
        
        if (minYear != null && car.year < minYear) {
          return false;
        }
        
        if (maxYear != null && car.year > maxYear) {
          return false;
        }
        
        if (condition != null && condition != 'All' && 
            car.condition.toLowerCase() != condition.toLowerCase()) {
          return false;
        }
        
        return true;
      }).toList();
    } catch (e) {
      throw Exception('Failed to filter cars: $e');
    }
  }

  // Get cars by brand
  Future<List<Car>> getCarsByBrand(String brand) async {
    try {
      final cars = await getAllCars();
      return cars.where((car) => 
          car.brand.toLowerCase() == brand.toLowerCase()).toList();
    } catch (e) {
      throw Exception('Failed to get cars by brand: $e');
    }
  }

  // Get cars by fuel type
  Future<List<Car>> getCarsByFuelType(String fuelType) async {
    try {
      final cars = await getAllCars();
      return cars.where((car) => 
          car.fuelType.toLowerCase() == fuelType.toLowerCase()).toList();
    } catch (e) {
      throw Exception('Failed to get cars by fuel type: $e');
    }
  }

  // Get unique brands
  Future<List<String>> getUniqueBrands() async {
    try {
      final cars = await getAllCars();
      final brands = cars.map((car) => car.brand).toSet().toList();
      brands.sort();
      return brands;
    } catch (e) {
      throw Exception('Failed to get unique brands: $e');
    }
  }

  // Get unique fuel types
  Future<List<String>> getUniqueFuelTypes() async {
    try {
      final cars = await getAllCars();
      final fuelTypes = cars.map((car) => car.fuelType).toSet().toList();
      fuelTypes.sort();
      return fuelTypes;
    } catch (e) {
      throw Exception('Failed to get unique fuel types: $e');
    }
  }

  // Clear all data
  Future<void> clearAllData() async {
    try {
      final prefs = await SharedPreferences.getInstance();
      await prefs.remove(_carsKey);
    } catch (e) {
      throw Exception('Failed to clear data: $e');
    }
  }

  // Backup data to JSON string
  Future<String> backupData() async {
    try {
      final cars = await getAllCars();
      return jsonEncode(cars.map((car) => car.toJson()).toList());
    } catch (e) {
      throw Exception('Failed to backup data: $e');
    }
  }

  // Restore data from JSON string
  Future<void> restoreData(String jsonData) async {
    try {
      final carsList = jsonDecode(jsonData) as List;
      final cars = carsList.map((carJson) => Car.fromJson(carJson)).toList();
      await _saveCars(cars);
    } catch (e) {
      throw Exception('Failed to restore data: $e');
    }
  }

  // Private method to save cars to local storage
  Future<void> _saveCars(List<Car> cars) async {
    try {
      final prefs = await SharedPreferences.getInstance();
      final carsJson = jsonEncode(cars.map((car) => car.toJson()).toList());
      await prefs.setString(_carsKey, carsJson);
    } catch (e) {
      throw Exception('Failed to save cars: $e');
    }
  }

  // Generate sample cars for demo purposes
  List<Car> _getSampleCars() {
    final now = DateTime.now();
    
    return [
      Car(
        id: _uuid.v4(),
        brand: 'Toyota',
        model: 'Camry',
        year: 2022,
        color: 'Silver',
        fuelType: 'Gasoline',
        engineSize: 2.5,
        mileage: 25000,
        transmission: 'Automatic',
        price: 28500.00,
        condition: 'Excellent',
        description: 'Well-maintained Toyota Camry with low mileage.',
        features: ['Backup Camera', 'Bluetooth', 'Cruise Control', 'Keyless Entry'],
        createdAt: now,
        updatedAt: now,
        fuelLevel: 85.0,
        temperature: 22.0,
        batteryLevel: 95.0,
      ),
      Car(
        id: _uuid.v4(),
        brand: 'Honda',
        model: 'Civic',
        year: 2021,
        color: 'Blue',
        fuelType: 'Gasoline',
        engineSize: 1.5,
        mileage: 32000,
        transmission: 'Manual',
        price: 22000.00,
        condition: 'Good',
        description: 'Sporty Honda Civic with manual transmission.',
        features: ['Sunroof', 'Sport Mode', 'Apple CarPlay', 'LED Headlights'],
        createdAt: now,
        updatedAt: now,
        fuelLevel: 70.0,
        temperature: 24.0,
        batteryLevel: 88.0,
      ),
      Car(
        id: _uuid.v4(),
        brand: 'Tesla',
        model: 'Model 3',
        year: 2023,
        color: 'White',
        fuelType: 'Electric',
        engineSize: 0.0,
        mileage: 8000,
        transmission: 'Automatic',
        price: 45000.00,
        condition: 'Excellent',
        description: 'Latest Tesla Model 3 with autopilot features.',
        features: ['Autopilot', 'Supercharging', 'Premium Audio', 'Glass Roof'],
        createdAt: now,
        updatedAt: now,
        fuelLevel: 90.0,
        temperature: 20.0,
        batteryLevel: 92.0,
        gpsOn: true,
      ),
      Car(
        id: _uuid.v4(),
        brand: 'BMW',
        model: 'X5',
        year: 2020,
        color: 'Black',
        fuelType: 'Gasoline',
        engineSize: 3.0,
        mileage: 45000,
        transmission: 'Automatic',
        price: 55000.00,
        condition: 'Good',
        description: 'Luxury BMW X5 SUV with premium features.',
        features: ['Leather Seats', 'Navigation', 'Heated Seats', 'Panoramic Roof'],
        createdAt: now,
        updatedAt: now,
        fuelLevel: 60.0,
        temperature: 25.0,
        batteryLevel: 85.0,
      ),
      Car(
        id: _uuid.v4(),
        brand: 'Ford',
        model: 'Mustang',
        year: 2022,
        color: 'Red',
        fuelType: 'Gasoline',
        engineSize: 5.0,
        mileage: 15000,
        transmission: 'Manual',
        price: 38000.00,
        condition: 'Excellent',
        description: 'Classic Ford Mustang GT with V8 engine.',
        features: ['V8 Engine', 'Performance Package', 'Racing Stripes', 'Brembo Brakes'],
        createdAt: now,
        updatedAt: now,
        fuelLevel: 75.0,
        temperature: 30.0,
        batteryLevel: 90.0,
      ),
      Car(
        id: _uuid.v4(),
        brand: 'Audi',
        model: 'A4',
        year: 2021,
        color: 'Gray',
        fuelType: 'Gasoline',
        engineSize: 2.0,
        mileage: 28000,
        transmission: 'Automatic',
        price: 35000.00,
        condition: 'Good',
        description: 'Premium Audi A4 sedan with quattro all-wheel drive.',
        features: ['Quattro AWD', 'Virtual Cockpit', 'Premium Plus', 'Bang & Olufsen'],
        createdAt: now,
        updatedAt: now,
        fuelLevel: 80.0,
        temperature: 21.0,
        batteryLevel: 87.0,
      ),
    ];
  }
}