class AppConstants {
  // App Information
  static const String appName = 'Car Manager';
  static const String appVersion = '1.0.0';
  
  // Colors
  static const int primaryColor = 0xFF2196F3;
  static const int secondaryColor = 0xFF03DAC6;
  static const int errorColor = 0xFFB00020;
  static const int surfaceColor = 0xFFFFFFFF;
  static const int backgroundColor = 0xFFF5F5F5;
  
  // Dark theme colors
  static const int darkPrimaryColor = 0xFF1976D2;
  static const int darkSecondaryColor = 0xFF018786;
  static const int darkSurfaceColor = 0xFF121212;
  static const int darkBackgroundColor = 0xFF000000;
  
  // Car control colors
  static const int engineOnColor = 0xFF4CAF50;
  static const int engineOffColor = 0xFF9E9E9E;
  static const int lockedColor = 0xFFF44336;
  static const int unlockedColor = 0xFF4CAF50;
  static const int lightsOnColor = 0xFFFFEB3B;
  static const int lightsOffColor = 0xFF9E9E9E;
  static const int airConditioningOnColor = 0xFF2196F3;
  static const int airConditioningOffColor = 0xFF9E9E9E;
  static const int alarmOnColor = 0xFFFF5722;
  static const int alarmOffColor = 0xFF9E9E9E;
  static const int gpsOnColor = 0xFF4CAF50;
  static const int gpsOffColor = 0xFF9E9E9E;
  
  // Spacing
  static const double paddingSmall = 8.0;
  static const double paddingMedium = 16.0;
  static const double paddingLarge = 24.0;
  static const double paddingXLarge = 32.0;
  
  static const double marginSmall = 8.0;
  static const double marginMedium = 16.0;
  static const double marginLarge = 24.0;
  static const double marginXLarge = 32.0;
  
  // Border radius
  static const double radiusSmall = 4.0;
  static const double radiusMedium = 8.0;
  static const double radiusLarge = 16.0;
  static const double radiusXLarge = 24.0;
  
  // Font sizes
  static const double fontSizeSmall = 12.0;
  static const double fontSizeMedium = 16.0;
  static const double fontSizeLarge = 20.0;
  static const double fontSizeXLarge = 24.0;
  static const double fontSizeXXLarge = 32.0;
  
  // Car brands
  static const List<String> carBrands = [
    'Toyota',
    'Honda',
    'Ford',
    'Chevrolet',
    'BMW',
    'Mercedes-Benz',
    'Audi',
    'Volkswagen',
    'Nissan',
    'Hyundai',
    'Kia',
    'Mazda',
    'Subaru',
    'Lexus',
    'Acura',
    'Infiniti',
    'Cadillac',
    'Lincoln',
    'Tesla',
    'Porsche',
    'Jaguar',
    'Land Rover',
    'Volvo',
    'Mitsubishi',
    'Genesis',
    'Alfa Romeo',
    'Maserati',
    'Ferrari',
    'Lamborghini',
    'Bentley',
    'Rolls-Royce',
  ];
  
  // Fuel types
  static const List<String> fuelTypes = [
    'Gasoline',
    'Diesel',
    'Electric',
    'Hybrid',
    'Plug-in Hybrid',
    'Hydrogen',
    'CNG',
    'LPG',
  ];
  
  // Transmission types
  static const List<String> transmissionTypes = [
    'Manual',
    'Automatic',
    'CVT',
    'Semi-Automatic',
    'Dual-Clutch',
  ];
  
  // Car conditions
  static const List<String> carConditions = [
    'Excellent',
    'Good',
    'Fair',
    'Poor',
  ];
  
  // Car colors
  static const List<String> carColors = [
    'White',
    'Black',
    'Silver',
    'Gray',
    'Red',
    'Blue',
    'Green',
    'Yellow',
    'Orange',
    'Purple',
    'Brown',
    'Gold',
    'Beige',
    'Maroon',
    'Navy',
  ];
  
  // Gear types
  static const List<String> gearTypes = [
    'P', // Park
    'R', // Reverse
    'N', // Neutral
    'D', // Drive
    'D1', // Drive 1st gear
    'D2', // Drive 2nd gear
    'D3', // Drive 3rd gear
    'D4', // Drive 4th gear
    'S', // Sport
    'L', // Low
  ];
  
  // Temperature ranges
  static const double minTemperature = -40.0;
  static const double maxTemperature = 120.0;
  static const double minAirConditioningTemp = 16.0;
  static const double maxAirConditioningTemp = 30.0;
  
  // Speed ranges
  static const double minSpeed = 0.0;
  static const double maxSpeed = 300.0;
  
  // Fuel and battery ranges
  static const double minFuelLevel = 0.0;
  static const double maxFuelLevel = 100.0;
  static const double minBatteryLevel = 0.0;
  static const double maxBatteryLevel = 100.0;
  
  // Animation durations
  static const int animationDurationShort = 200;
  static const int animationDurationMedium = 300;
  static const int animationDurationLong = 500;
  
  // API endpoints (for future use)
  static const String baseUrl = 'https://api.carmanager.com';
  static const String carsEndpoint = '/cars';
  static const String authEndpoint = '/auth';
  
  // Storage keys
  static const String storageKeyCars = 'cars_data';
  static const String storageKeySettings = 'app_settings';
  static const String storageKeyTheme = 'theme_mode';
  static const String storageKeyLanguage = 'language';
  
  // Default values
  static const String defaultCarImageUrl = 'assets/images/car_placeholder.png';
  static const String defaultProfileImageUrl = 'assets/images/profile_placeholder.png';
  
  // Validation rules
  static const int minCarYear = 1900;
  static const int maxCarYear = 2030;
  static const double minPrice = 0.0;
  static const double maxPrice = 1000000.0;
  static const double minEngineSize = 0.0;
  static const double maxEngineSize = 10.0;
  static const int minMileage = 0;
  static const int maxMileage = 1000000;
  
  // Car features
  static const List<String> commonCarFeatures = [
    'Air Conditioning',
    'Power Steering',
    'Power Windows',
    'Power Locks',
    'Cruise Control',
    'Bluetooth',
    'USB Port',
    'Backup Camera',
    'Parking Sensors',
    'Blind Spot Monitoring',
    'Lane Departure Warning',
    'Automatic Emergency Braking',
    'Adaptive Cruise Control',
    'Keyless Entry',
    'Push Button Start',
    'Remote Start',
    'Heated Seats',
    'Leather Seats',
    'Sunroof',
    'Navigation System',
    'Premium Audio',
    'Wireless Charging',
    'Apple CarPlay',
    'Android Auto',
    'All-Wheel Drive',
    'Traction Control',
    'Stability Control',
    'Anti-lock Brakes',
    'Airbags',
    'Fog Lights',
    'LED Headlights',
    'Xenon Headlights',
    'Roof Rack',
    'Tow Package',
    'Sport Package',
    'Premium Package',
  ];
  
  // Error messages
  static const String errorGeneric = 'An error occurred. Please try again.';
  static const String errorNetwork = 'Network error. Please check your connection.';
  static const String errorNotFound = 'Requested item not found.';
  static const String errorUnauthorized = 'Unauthorized access.';
  static const String errorValidation = 'Please check your input and try again.';
  
  // Success messages
  static const String successCarAdded = 'Car added successfully!';
  static const String successCarUpdated = 'Car updated successfully!';
  static const String successCarDeleted = 'Car deleted successfully!';
  static const String successDataSaved = 'Data saved successfully!';
  
  // Car control messages
  static const String engineStarted = 'Engine started';
  static const String engineStopped = 'Engine stopped';
  static const String carLocked = 'Car locked';
  static const String carUnlocked = 'Car unlocked';
  static const String lightsOn = 'Lights turned on';
  static const String lightsOff = 'Lights turned off';
  static const String airConditioningOn = 'Air conditioning turned on';
  static const String airConditioningOff = 'Air conditioning turned off';
  static const String alarmOn = 'Alarm activated';
  static const String alarmOff = 'Alarm deactivated';
  static const String gpsOn = 'GPS enabled';
  static const String gpsOff = 'GPS disabled';
  
  // Warning messages
  static const String warningLowFuel = 'Low fuel level!';
  static const String warningHighTemperature = 'Engine temperature is high!';
  static const String warningLowBattery = 'Low battery level!';
  static const String warningMaintenanceNeeded = 'Maintenance required!';
  
  // Route names
  static const String routeHome = '/';
  static const String routeCarList = '/cars';
  static const String routeCarDetails = '/car-details';
  static const String routeCarControl = '/car-control';
  static const String routeAddCar = '/add-car';
  static const String routeEditCar = '/edit-car';
  static const String routeSettings = '/settings';
  static const String routeAbout = '/about';
  
  // Tab names
  static const String tabCars = 'Cars';
  static const String tabControl = 'Control';
  static const String tabSettings = 'Settings';
  static const String tabProfile = 'Profile';
}