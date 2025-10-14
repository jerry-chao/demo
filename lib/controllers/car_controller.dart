import 'package:get/get.dart';
import '../models/car.dart';
import '../data/car_repository.dart';
import '../utils/constants.dart';

class CarController extends GetxController {
  final CarRepository _repository = CarRepository();
  
  // Observable lists and properties
  final RxList<Car> _cars = <Car>[].obs;
  final Rx<Car?> _selectedCar = Rx<Car?>(null);
  final RxBool _isLoading = false.obs;
  final RxString _searchQuery = ''.obs;
  final RxString _selectedBrand = 'All'.obs;
  final RxString _selectedFuelType = 'All'.obs;
  final RxDouble _minPrice = 0.0.obs;
  final RxDouble _maxPrice = 100000.0.obs;
  
  // Car control states (for the selected car)
  final RxBool _isEngineOn = false.obs;
  final RxDouble _speed = 0.0.obs;
  final RxDouble _fuelLevel = 100.0.obs;
  final RxDouble _temperature = 20.0.obs;
  final RxBool _isLocked = true.obs;
  final RxBool _lightsOn = false.obs;
  final RxBool _airConditioningOn = false.obs;
  final RxDouble _airConditioningTemp = 22.0.obs;
  final RxString _currentGear = 'P'.obs;
  final RxDouble _batteryLevel = 100.0.obs;
  final RxBool _alarmOn = false.obs;
  final RxBool _gpsOn = true.obs;

  // Getters
  List<Car> get cars => _cars;
  Car? get selectedCar => _selectedCar.value;
  bool get isLoading => _isLoading.value;
  String get searchQuery => _searchQuery.value;
  String get selectedBrand => _selectedBrand.value;
  String get selectedFuelType => _selectedFuelType.value;
  double get minPrice => _minPrice.value;
  double get maxPrice => _maxPrice.value;
  
  // Car control getters
  bool get isEngineOn => _isEngineOn.value;
  double get speed => _speed.value;
  double get fuelLevel => _fuelLevel.value;
  double get temperature => _temperature.value;
  bool get isLocked => _isLocked.value;
  bool get lightsOn => _lightsOn.value;
  bool get airConditioningOn => _airConditioningOn.value;
  double get airConditioningTemp => _airConditioningTemp.value;
  String get currentGear => _currentGear.value;
  double get batteryLevel => _batteryLevel.value;
  bool get alarmOn => _alarmOn.value;
  bool get gpsOn => _gpsOn.value;

  // String getters for display
  String get speedString => '${speed.toStringAsFixed(0)} km/h';
  String get temperatureString => '${temperature.toStringAsFixed(1)}°C';

  // Filtered cars based on search and filters
  List<Car> get filteredCars {
    List<Car> filtered = _cars;
    
    // Apply search filter
    if (_searchQuery.value.isNotEmpty) {
      filtered = filtered.where((car) {
        final query = _searchQuery.value.toLowerCase();
        return car.brand.toLowerCase().contains(query) ||
               car.model.toLowerCase().contains(query) ||
               car.fullName.toLowerCase().contains(query);
      }).toList();
    }
    
    // Apply brand filter
    if (_selectedBrand.value != 'All') {
      filtered = filtered.where((car) => 
          car.brand.toLowerCase() == _selectedBrand.value.toLowerCase()).toList();
    }
    
    // Apply fuel type filter
    if (_selectedFuelType.value != 'All') {
      filtered = filtered.where((car) => 
          car.fuelType.toLowerCase() == _selectedFuelType.value.toLowerCase()).toList();
    }
    
    // Apply price filter
    filtered = filtered.where((car) => 
        car.price >= _minPrice.value && car.price <= _maxPrice.value).toList();
    
    return filtered;
  }

  // Get unique brands from cars
  List<String> get availableBrands {
    final brands = _cars.map((car) => car.brand).toSet().toList();
    brands.sort();
    return ['All', ...brands];
  }

  // Get unique fuel types from cars
  List<String> get availableFuelTypes {
    final fuelTypes = _cars.map((car) => car.fuelType).toSet().toList();
    fuelTypes.sort();
    return ['All', ...fuelTypes];
  }

  @override
  void onInit() {
    super.onInit();
    loadCars();
    // Start periodic updates for car control states
    ever(_selectedCar, (car) {
      if (car != null) {
        _updateCarControlStates(car);
      }
    });
  }

  // Load cars from repository
  Future<void> loadCars() async {
    try {
      _isLoading.value = true;
      final cars = await _repository.getAllCars();
      _cars.assignAll(cars);
    } catch (e) {
      Get.snackbar(
        'Error',
        'Failed to load cars: ${e.toString()}',
        snackPosition: SnackPosition.BOTTOM,
      );
    } finally {
      _isLoading.value = false;
    }
  }

  // Add a new car
  Future<void> addCar(Car car) async {
    try {
      _isLoading.value = true;
      final newCar = await _repository.addCar(car);
      _cars.add(newCar);
      Get.snackbar(
        'Success',
        'Car added successfully',
        snackPosition: SnackPosition.BOTTOM,
      );
    } catch (e) {
      Get.snackbar(
        'Error',
        'Failed to add car: ${e.toString()}',
        snackPosition: SnackPosition.BOTTOM,
      );
    } finally {
      _isLoading.value = false;
    }
  }

  // Update a car
  Future<void> updateCar(Car car) async {
    try {
      _isLoading.value = true;
      final updatedCar = await _repository.updateCar(car);
      final index = _cars.indexWhere((c) => c.id == car.id);
      if (index != -1) {
        _cars[index] = updatedCar;
        if (_selectedCar.value?.id == car.id) {
          _selectedCar.value = updatedCar;
        }
      }
      Get.snackbar(
        'Success',
        'Car updated successfully',
        snackPosition: SnackPosition.BOTTOM,
      );
    } catch (e) {
      Get.snackbar(
        'Error',
        'Failed to update car: ${e.toString()}',
        snackPosition: SnackPosition.BOTTOM,
      );
    } finally {
      _isLoading.value = false;
    }
  }

  // Delete a car
  Future<void> deleteCar(String carId) async {
    try {
      _isLoading.value = true;
      await _repository.deleteCar(carId);
      _cars.removeWhere((car) => car.id == carId);
      if (_selectedCar.value?.id == carId) {
        _selectedCar.value = null;
      }
      Get.snackbar(
        'Success',
        'Car deleted successfully',
        snackPosition: SnackPosition.BOTTOM,
      );
    } catch (e) {
      Get.snackbar(
        'Error',
        'Failed to delete car: ${e.toString()}',
        snackPosition: SnackPosition.BOTTOM,
      );
    } finally {
      _isLoading.value = false;
    }
  }

  // Select a car for control
  void selectCar(Car car) {
    _selectedCar.value = car;
    _updateCarControlStates(car);
  }

  // Update car control states based on selected car
  void _updateCarControlStates(Car car) {
    _isEngineOn.value = car.isEngineOn;
    _speed.value = car.speed;
    _fuelLevel.value = car.fuelLevel;
    _temperature.value = car.temperature;
    _isLocked.value = car.isLocked;
    _lightsOn.value = car.lightsOn;
    _airConditioningOn.value = car.airConditioningOn;
    _airConditioningTemp.value = car.airConditioningTemp;
    _currentGear.value = car.currentGear;
    _batteryLevel.value = car.batteryLevel;
    _alarmOn.value = car.alarmOn;
    _gpsOn.value = car.gpsOn;
  }

  // Car control methods
  Future<void> toggleEngine() async {
    if (_selectedCar.value == null) return;
    
    _isEngineOn.value = !_isEngineOn.value;
    if (!_isEngineOn.value) {
      _speed.value = 0.0;
      _currentGear.value = 'P';
    }
    await _updateSelectedCar();
  }

  Future<void> toggleLock() async {
    if (_selectedCar.value == null) return;
    
    _isLocked.value = !_isLocked.value;
    if (_isLocked.value) {
      _isEngineOn.value = false;
      _speed.value = 0.0;
      _lightsOn.value = false;
      _airConditioningOn.value = false;
    }
    await _updateSelectedCar();
  }

  Future<void> toggleLights() async {
    if (_selectedCar.value == null) return;
    
    _lightsOn.value = !_lightsOn.value;
    await _updateSelectedCar();
  }

  Future<void> toggleAirConditioning() async {
    if (_selectedCar.value == null) return;
    
    _airConditioningOn.value = !_airConditioningOn.value;
    await _updateSelectedCar();
  }

  Future<void> setAirConditioningTemp(double temp) async {
    if (_selectedCar.value == null) return;
    
    _airConditioningTemp.value = temp.clamp(16.0, 30.0);
    await _updateSelectedCar();
  }

  Future<void> setSpeed(double newSpeed) async {
    if (_selectedCar.value == null || !_isEngineOn.value) return;
    
    _speed.value = newSpeed.clamp(0.0, 200.0);
    
    // Auto gear shifting based on speed
    if (_speed.value == 0) {
      _currentGear.value = 'P';
    } else if (_speed.value < 20) {
      _currentGear.value = 'D1';
    } else if (_speed.value < 60) {
      _currentGear.value = 'D2';
    } else if (_speed.value < 100) {
      _currentGear.value = 'D3';
    } else {
      _currentGear.value = 'D4';
    }
    
    // Simulate fuel consumption
    if (_speed.value > 0) {
      _fuelLevel.value = (_fuelLevel.value - 0.1).clamp(0.0, 100.0);
    }
    
    await _updateSelectedCar();
  }

  Future<void> setGear(String gear) async {
    if (_selectedCar.value == null) return;
    
    _currentGear.value = gear;
    if (gear == 'P') {
      _speed.value = 0.0;
    }
    await _updateSelectedCar();
  }

  Future<void> toggleAlarm() async {
    if (_selectedCar.value == null) return;
    
    _alarmOn.value = !_alarmOn.value;
    await _updateSelectedCar();
  }

  Future<void> toggleGPS() async {
    if (_selectedCar.value == null) return;
    
    _gpsOn.value = !_gpsOn.value;
    await _updateSelectedCar();
  }

  // Update the selected car with current control states
  Future<void> _updateSelectedCar() async {
    if (_selectedCar.value == null) return;
    
    final updatedCar = _selectedCar.value!.copyWith(
      isEngineOn: _isEngineOn.value,
      speed: _speed.value,
      fuelLevel: _fuelLevel.value,
      temperature: _temperature.value,
      isLocked: _isLocked.value,
      lightsOn: _lightsOn.value,
      airConditioningOn: _airConditioningOn.value,
      airConditioningTemp: _airConditioningTemp.value,
      currentGear: _currentGear.value,
      batteryLevel: _batteryLevel.value,
      alarmOn: _alarmOn.value,
      gpsOn: _gpsOn.value,
      updatedAt: DateTime.now(),
    );
    
    await updateCar(updatedCar);
  }

  // Search and filter methods
  void setSearchQuery(String query) {
    _searchQuery.value = query;
  }

  void setSelectedBrand(String brand) {
    _selectedBrand.value = brand;
  }

  void setSelectedFuelType(String fuelType) {
    _selectedFuelType.value = fuelType;
  }

  void setPriceRange(double min, double max) {
    _minPrice.value = min;
    _maxPrice.value = max;
  }

  void clearFilters() {
    _searchQuery.value = '';
    _selectedBrand.value = 'All';
    _selectedFuelType.value = 'All';
    _minPrice.value = 0.0;
    _maxPrice.value = 100000.0;
  }

  // Simulate car data refresh
  void refreshCarData() {
    if (_selectedCar.value == null) return;
    
    // Simulate some realistic changes
    if (_isEngineOn.value) {
      // Engine temperature simulation
      _temperature.value = (_temperature.value + 0.5).clamp(20.0, 110.0);
      
      // Battery level changes based on usage
      if (_lightsOn.value || _airConditioningOn.value) {
        _batteryLevel.value = (_batteryLevel.value - 0.1).clamp(0.0, 100.0);
      }
    } else {
      // Cool down when engine is off
      _temperature.value = (_temperature.value - 0.2).clamp(20.0, 110.0);
    }
    
    update();
  }
}