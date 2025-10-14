import 'package:flutter/material.dart';
import 'package:get/get.dart';
import '../controllers/car_controller.dart';
import '../models/car.dart';
import '../utils/constants.dart';

class EditCarPage extends StatefulWidget {
  const EditCarPage({Key? key}) : super(key: key);

  @override
  State<EditCarPage> createState() => _EditCarPageState();
}

class _EditCarPageState extends State<EditCarPage> {
  final _formKey = GlobalKey<FormState>();
  final CarController carController = Get.find<CarController>();
  
  late Car _car;

  // Form controllers
  final _brandController = TextEditingController();
  final _modelController = TextEditingController();
  final _yearController = TextEditingController();
  final _colorController = TextEditingController();
  final _engineSizeController = TextEditingController();
  final _mileageController = TextEditingController();
  final _priceController = TextEditingController();
  final _descriptionController = TextEditingController();

  // Selected values
  String _selectedFuelType = AppConstants.fuelTypes.first;
  String _selectedTransmission = AppConstants.transmissionTypes.first;
  String _selectedCondition = AppConstants.carConditions.first;
  List<String> _selectedFeatures = [];

  @override
  void initState() {
    super.initState();
    _car = Get.arguments as Car;
    _initializeFields();
  }

  void _initializeFields() {
    _brandController.text = _car.brand;
    _modelController.text = _car.model;
    _yearController.text = _car.year.toString();
    _colorController.text = _car.color;
    _engineSizeController.text = _car.engineSize.toString();
    _mileageController.text = _car.mileage.toString();
    _priceController.text = _car.price.toString();
    _descriptionController.text = _car.description ?? '';
    
    _selectedFuelType = _car.fuelType;
    _selectedTransmission = _car.transmission;
    _selectedCondition = _car.condition;
    _selectedFeatures = List<String>.from(_car.features);
  }

  @override
  void dispose() {
    _brandController.dispose();
    _modelController.dispose();
    _yearController.dispose();
    _colorController.dispose();
    _engineSizeController.dispose();
    _mileageController.dispose();
    _priceController.dispose();
    _descriptionController.dispose();
    super.dispose();
  }

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      backgroundColor: const Color(AppConstants.backgroundColor),
      appBar: AppBar(
        title: const Text(
          'Edit Car',
          style: TextStyle(
            fontSize: AppConstants.fontSizeLarge,
            fontWeight: FontWeight.bold,
          ),
        ),
        backgroundColor: const Color(AppConstants.primaryColor),
        foregroundColor: Colors.white,
        elevation: 2,
        actions: [
          TextButton(
            onPressed: _updateCar,
            child: const Text(
              'Update',
              style: TextStyle(
                color: Colors.white,
                fontSize: AppConstants.fontSizeMedium,
                fontWeight: FontWeight.bold,
              ),
            ),
          ),
        ],
      ),
      body: Form(
        key: _formKey,
        child: SingleChildScrollView(
          padding: const EdgeInsets.all(AppConstants.paddingMedium),
          child: Column(
            crossAxisAlignment: CrossAxisAlignment.start,
            children: [
              // Basic Information Section
              _buildSectionCard(
                'Basic Information',
                [
                  _buildTextFormField(
                    controller: _brandController,
                    label: 'Brand',
                    hint: 'e.g., Toyota, Honda, BMW',
                    icon: Icons.branding_watermark,
                    validator: (value) {
                      if (value == null || value.isEmpty) {
                        return 'Please enter car brand';
                      }
                      return null;
                    },
                  ),
                  const SizedBox(height: AppConstants.marginMedium),
                  _buildTextFormField(
                    controller: _modelController,
                    label: 'Model',
                    hint: 'e.g., Camry, Civic, X5',
                    icon: Icons.directions_car,
                    validator: (value) {
                      if (value == null || value.isEmpty) {
                        return 'Please enter car model';
                      }
                      return null;
                    },
                  ),
                  const SizedBox(height: AppConstants.marginMedium),
                  Row(
                    children: [
                      Expanded(
                        child: _buildTextFormField(
                          controller: _yearController,
                          label: 'Year',
                          hint: '2020',
                          icon: Icons.calendar_today,
                          keyboardType: TextInputType.number,
                          validator: (value) {
                            if (value == null || value.isEmpty) {
                              return 'Please enter year';
                            }
                            final year = int.tryParse(value);
                            if (year == null || year < AppConstants.minCarYear || year > AppConstants.maxCarYear) {
                              return 'Enter valid year (${AppConstants.minCarYear}-${AppConstants.maxCarYear})';
                            }
                            return null;
                          },
                        ),
                      ),
                      const SizedBox(width: AppConstants.marginMedium),
                      Expanded(
                        child: _buildTextFormField(
                          controller: _colorController,
                          label: 'Color',
                          hint: 'Red, Blue, White',
                          icon: Icons.palette,
                          validator: (value) {
                            if (value == null || value.isEmpty) {
                              return 'Please enter color';
                            }
                            return null;
                          },
                        ),
                      ),
                    ],
                  ),
                ],
              ),

              const SizedBox(height: AppConstants.marginLarge),

              // Specifications Section
              _buildSectionCard(
                'Specifications',
                [
                  _buildDropdownField(
                    label: 'Fuel Type',
                    value: _selectedFuelType,
                    items: AppConstants.fuelTypes,
                    icon: Icons.local_gas_station,
                    onChanged: (value) {
                      setState(() {
                        _selectedFuelType = value!;
                      });
                    },
                  ),
                  const SizedBox(height: AppConstants.marginMedium),
                  _buildDropdownField(
                    label: 'Transmission',
                    value: _selectedTransmission,
                    items: AppConstants.transmissionTypes,
                    icon: Icons.settings,
                    onChanged: (value) {
                      setState(() {
                        _selectedTransmission = value!;
                      });
                    },
                  ),
                  const SizedBox(height: AppConstants.marginMedium),
                  Row(
                    children: [
                      Expanded(
                        child: _buildTextFormField(
                          controller: _engineSizeController,
                          label: 'Engine Size (L)',
                          hint: '2.5',
                          icon: Icons.engineering,
                          keyboardType: TextInputType.numberWithOptions(decimal: true),
                          validator: (value) {
                            if (value == null || value.isEmpty) {
                              return 'Please enter engine size';
                            }
                            final size = double.tryParse(value);
                            if (size == null || size < AppConstants.minEngineSize || size > AppConstants.maxEngineSize) {
                              return 'Enter valid size (${AppConstants.minEngineSize}-${AppConstants.maxEngineSize}L)';
                            }
                            return null;
                          },
                        ),
                      ),
                      const SizedBox(width: AppConstants.marginMedium),
                      Expanded(
                        child: _buildTextFormField(
                          controller: _mileageController,
                          label: 'Mileage (km)',
                          hint: '50000',
                          icon: Icons.speed,
                          keyboardType: TextInputType.number,
                          validator: (value) {
                            if (value == null || value.isEmpty) {
                              return 'Please enter mileage';
                            }
                            final mileage = int.tryParse(value);
                            if (mileage == null || mileage < AppConstants.minMileage || mileage > AppConstants.maxMileage) {
                              return 'Enter valid mileage';
                            }
                            return null;
                          },
                        ),
                      ),
                    ],
                  ),
                ],
              ),

              const SizedBox(height: AppConstants.marginLarge),

              // Pricing & Condition Section
              _buildSectionCard(
                'Pricing & Condition',
                [
                  _buildTextFormField(
                    controller: _priceController,
                    label: 'Price (\$)',
                    hint: '25000',
                    icon: Icons.attach_money,
                    keyboardType: TextInputType.numberWithOptions(decimal: true),
                    validator: (value) {
                      if (value == null || value.isEmpty) {
                        return 'Please enter price';
                      }
                      final price = double.tryParse(value);
                      if (price == null || price < AppConstants.minPrice || price > AppConstants.maxPrice) {
                        return 'Enter valid price (\$${AppConstants.minPrice}-\$${AppConstants.maxPrice})';
                      }
                      return null;
                    },
                  ),
                  const SizedBox(height: AppConstants.marginMedium),
                  _buildDropdownField(
                    label: 'Condition',
                    value: _selectedCondition,
                    items: AppConstants.carConditions,
                    icon: Icons.star,
                    onChanged: (value) {
                      setState(() {
                        _selectedCondition = value!;
                      });
                    },
                  ),
                ],
              ),

              const SizedBox(height: AppConstants.marginLarge),

              // Features Section
              _buildSectionCard(
                'Features',
                [
                  const Text(
                    'Select features that apply to your car:',
                    style: TextStyle(
                      fontSize: AppConstants.fontSizeMedium,
                      color: Colors.grey,
                    ),
                  ),
                  const SizedBox(height: AppConstants.marginMedium),
                  Wrap(
                    spacing: 8,
                    runSpacing: 8,
                    children: AppConstants.commonCarFeatures.map((feature) {
                      final isSelected = _selectedFeatures.contains(feature);
                      return FilterChip(
                        label: Text(
                          feature,
                          style: TextStyle(
                            fontSize: AppConstants.fontSizeSmall,
                            color: isSelected ? Colors.white : const Color(AppConstants.primaryColor),
                          ),
                        ),
                        selected: isSelected,
                        onSelected: (selected) {
                          setState(() {
                            if (selected) {
                              _selectedFeatures.add(feature);
                            } else {
                              _selectedFeatures.remove(feature);
                            }
                          });
                        },
                        backgroundColor: Colors.white,
                        selectedColor: const Color(AppConstants.primaryColor),
                        checkmarkColor: Colors.white,
                        side: BorderSide(
                          color: isSelected ? const Color(AppConstants.primaryColor) : Colors.grey.shade400,
                        ),
                      );
                    }).toList(),
                  ),
                ],
              ),

              const SizedBox(height: AppConstants.marginLarge),

              // Description Section
              _buildSectionCard(
                'Description (Optional)',
                [
                  _buildTextFormField(
                    controller: _descriptionController,
                    label: 'Description',
                    hint: 'Describe the car condition, history, or any special notes...',
                    icon: Icons.description,
                    maxLines: 4,
                  ),
                ],
              ),

              const SizedBox(height: AppConstants.marginXLarge),
            ],
          ),
        ),
      ),
      bottomNavigationBar: Container(
        padding: const EdgeInsets.all(AppConstants.paddingMedium),
        decoration: BoxDecoration(
          color: Colors.white,
          boxShadow: [
            BoxShadow(
              color: Colors.black.withOpacity(0.1),
              blurRadius: 10,
              offset: const Offset(0, -5),
            ),
          ],
        ),
        child: Row(
          children: [
            Expanded(
              child: OutlinedButton(
                onPressed: () => Get.back(),
                style: OutlinedButton.styleFrom(
                  foregroundColor: const Color(AppConstants.primaryColor),
                  side: const BorderSide(color: Color(AppConstants.primaryColor)),
                  padding: const EdgeInsets.symmetric(vertical: 16),
                ),
                child: const Text('Cancel'),
              ),
            ),
            const SizedBox(width: AppConstants.marginMedium),
            Expanded(
              child: ElevatedButton(
                onPressed: _updateCar,
                style: ElevatedButton.styleFrom(
                  backgroundColor: const Color(AppConstants.primaryColor),
                  foregroundColor: Colors.white,
                  padding: const EdgeInsets.symmetric(vertical: 16),
                ),
                child: const Text('Update Car'),
              ),
            ),
          ],
        ),
      ),
    );
  }

  Widget _buildSectionCard(String title, List<Widget> children) {
    return Card(
      elevation: 2,
      shape: RoundedRectangleBorder(
        borderRadius: BorderRadius.circular(AppConstants.radiusLarge),
      ),
      child: Padding(
        padding: const EdgeInsets.all(AppConstants.paddingLarge),
        child: Column(
          crossAxisAlignment: CrossAxisAlignment.start,
          children: [
            Text(
              title,
              style: const TextStyle(
                fontSize: AppConstants.fontSizeLarge,
                fontWeight: FontWeight.bold,
              ),
            ),
            const SizedBox(height: AppConstants.marginMedium),
            ...children,
          ],
        ),
      ),
    );
  }

  Widget _buildTextFormField({
    required TextEditingController controller,
    required String label,
    required String hint,
    required IconData icon,
    TextInputType? keyboardType,
    String? Function(String?)? validator,
    int maxLines = 1,
  }) {
    return TextFormField(
      controller: controller,
      keyboardType: keyboardType,
      validator: validator,
      maxLines: maxLines,
      decoration: InputDecoration(
        labelText: label,
        hintText: hint,
        prefixIcon: Icon(icon, color: const Color(AppConstants.primaryColor)),
        border: OutlineInputBorder(
          borderRadius: BorderRadius.circular(AppConstants.radiusMedium),
        ),
        focusedBorder: OutlineInputBorder(
          borderRadius: BorderRadius.circular(AppConstants.radiusMedium),
          borderSide: const BorderSide(color: Color(AppConstants.primaryColor), width: 2),
        ),
        contentPadding: const EdgeInsets.symmetric(
          horizontal: AppConstants.paddingMedium,
          vertical: AppConstants.paddingMedium,
        ),
      ),
    );
  }

  Widget _buildDropdownField({
    required String label,
    required String value,
    required List<String> items,
    required IconData icon,
    required Function(String?) onChanged,
  }) {
    return DropdownButtonFormField<String>(
      value: value,
      decoration: InputDecoration(
        labelText: label,
        prefixIcon: Icon(icon, color: const Color(AppConstants.primaryColor)),
        border: OutlineInputBorder(
          borderRadius: BorderRadius.circular(AppConstants.radiusMedium),
        ),
        focusedBorder: OutlineInputBorder(
          borderRadius: BorderRadius.circular(AppConstants.radiusMedium),
          borderSide: const BorderSide(color: Color(AppConstants.primaryColor), width: 2),
        ),
        contentPadding: const EdgeInsets.symmetric(
          horizontal: AppConstants.paddingMedium,
          vertical: AppConstants.paddingMedium,
        ),
      ),
      items: items.map((item) {
        return DropdownMenuItem<String>(
          value: item,
          child: Text(item),
        );
      }).toList(),
      onChanged: onChanged,
    );
  }

  void _updateCar() {
    if (_formKey.currentState!.validate()) {
      final updatedCar = _car.copyWith(
        brand: _brandController.text.trim(),
        model: _modelController.text.trim(),
        year: int.parse(_yearController.text.trim()),
        color: _colorController.text.trim(),
        fuelType: _selectedFuelType,
        engineSize: double.parse(_engineSizeController.text.trim()),
        mileage: int.parse(_mileageController.text.trim()),
        transmission: _selectedTransmission,
        price: double.parse(_priceController.text.trim()),
        condition: _selectedCondition,
        description: _descriptionController.text.trim().isEmpty 
            ? null 
            : _descriptionController.text.trim(),
        features: _selectedFeatures,
        updatedAt: DateTime.now(),
      );

      carController.updateCar(updatedCar).then((_) {
        Get.back();
      });
    }
  }
}